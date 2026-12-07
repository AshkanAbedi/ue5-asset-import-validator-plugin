// Copyright 2026 Ashkan Abedi.

#include "ImportValidationHandler.h"

#include "AssetImportValidatorLog.h"
#include "AssetImportValidatorSettings.h"
#include "AssetRules.h"
#include "Editor.h"
#include "Logging/MessageLog.h"
#include "Misc/CoreDelegates.h"
#include "Misc/UObjectToken.h"
#include "ObjectTools.h"
#include "Subsystems/ImportSubsystem.h"
#include "TimerManager.h"
#include "ValidatorNotifications.h"

#define LOCTEXT_NAMESPACE "AssetImportValidator"

void FImportValidationHandler::Register()
{
	if (GEditor)
	{
		BindToImportSubsystem();
	}
	else
	{
		PostEngineInitHandle = FCoreDelegates::OnPostEngineInit.AddRaw(this, &FImportValidationHandler::BindToImportSubsystem);
	}
}

void FImportValidationHandler::Unregister()
{
	FCoreDelegates::OnPostEngineInit.Remove(PostEngineInitHandle);

	if (GEditor)
	{
		if (UImportSubsystem* ImportSubsystem = GEditor->GetEditorSubsystem<UImportSubsystem>())
		{
			ImportSubsystem->OnAssetPostImport.Remove(PostImportHandle);
			ImportSubsystem->OnAssetReimport.Remove(ReimportHandle);
		}

		if (FlushTimer.IsValid())
		{
			GEditor->GetTimerManager()->ClearTimer(FlushTimer);
		}
	}

	PendingFailures.Reset();
	RecentReimports.Reset();
}

void FImportValidationHandler::BindToImportSubsystem()
{
	UImportSubsystem* ImportSubsystem = GEditor ? GEditor->GetEditorSubsystem<UImportSubsystem>() : nullptr;
	if (!ImportSubsystem)
	{
		UE_LOG(LogAssetImportValidator, Warning, TEXT("Import subsystem not available; assets will not be checked on import."));
		return;
	}

	PostImportHandle = ImportSubsystem->OnAssetPostImport.AddRaw(this, &FImportValidationHandler::HandleAssetPostImport);
	ReimportHandle = ImportSubsystem->OnAssetReimport.AddRaw(this, &FImportValidationHandler::HandleAssetReimport);
}

void FImportValidationHandler::HandleAssetPostImport(UFactory* /*Factory*/, UObject* Asset)
{
	const UAssetImportValidatorSettings& Settings = UAssetImportValidatorSettings::Get();
	if (!Settings.bValidateOnImport || !AssetImportValidator::HasRulesFor(Asset))
	{
		return;
	}

	TArray<FText> Errors;
	if (AssetImportValidator::ValidateAsset(*Asset, Errors))
	{
		UE_LOG(LogAssetImportValidator, Log, TEXT("%s passed import validation."), *Asset->GetPathName());
		return;
	}

	FMessageLog MessageLog(AssetImportValidator::MessageLogName);
	for (const FText& Error : Errors)
	{
		UE_LOG(LogAssetImportValidator, Error, TEXT("%s: %s"), *Asset->GetPathName(), *Error.ToString());
		MessageLog.Error()
			->AddToken(FUObjectToken::Create(Asset))
			->AddToken(FTextToken::Create(Error));
	}

	// Headless runs (CI, commandlets) only log: no one sees a notification, and a build machine
	// should report broken assets rather than change the project.
	if (Settings.ImportFailureAction == EAssetImportFailureAction::LogOnly || IsRunningCommandlet())
	{
		return;
	}

	FFailedImport& Failure = PendingFailures.AddDefaulted_GetRef();
	Failure.Asset = Asset;
	Failure.bDelete = Settings.ImportFailureAction == EAssetImportFailureAction::DeleteAsset;
	Failure.bIsReimport = RecentReimports.Contains(Asset);
	ScheduleFlush();
}

void FImportValidationHandler::HandleAssetReimport(UObject* Asset)
{
	// Legacy importers report the re-import after the post-import event, Interchange before it.
	bool bFoundPending = false;
	for (FFailedImport& Failure : PendingFailures)
	{
		if (Failure.Asset == Asset)
		{
			Failure.bIsReimport = true;
			bFoundPending = true;
		}
	}

	if (!bFoundPending && !IsRunningCommandlet())
	{
		RecentReimports.Add(Asset);
		ScheduleFlush();
	}
}

void FImportValidationHandler::ScheduleFlush()
{
	if (FlushTimer.IsValid() || !GEditor)
	{
		return;
	}

	FlushTimer = GEditor->GetTimerManager()->SetTimerForNextTick(FTimerDelegate::CreateRaw(this, &FImportValidationHandler::Flush));
}

void FImportValidationHandler::Flush()
{
	FlushTimer.Invalidate();

	TArray<FFailedImport> Failures = MoveTemp(PendingFailures);
	PendingFailures.Reset();
	RecentReimports.Reset();

	// The same asset can be reported more than once in one batch; count and delete it once.
	TArray<UObject*> FailedAssets;
	TArray<UObject*> AssetsToDelete;
	for (const FFailedImport& Failure : Failures)
	{
		UObject* Asset = Failure.Asset.Get();
		if (!Asset || FailedAssets.Contains(Asset))
		{
			continue;
		}

		FailedAssets.Add(Asset);
		if (Failure.bDelete && !Failure.bIsReimport)
		{
			AssetsToDelete.Add(Asset);
		}
	}

	if (FailedAssets.IsEmpty())
	{
		return;
	}

	int32 NumDeleted = 0;
	if (!AssetsToDelete.IsEmpty())
	{
		NumDeleted = ObjectTools::ForceDeleteObjects(AssetsToDelete, /*ShowConfirmation*/ false);
		UE_LOG(LogAssetImportValidator, Warning, TEXT("Deleted %d imported asset(s) that failed validation."), NumDeleted);
	}

	const FText Message = NumDeleted > 0
		? FText::Format(LOCTEXT("ImportFailedDeleted", "{0} imported {0}|plural(one=asset,other=assets) failed validation. {1} deleted."),
			FailedAssets.Num(), NumDeleted)
		: FText::Format(LOCTEXT("ImportFailed", "{0} imported {0}|plural(one=asset,other=assets) failed validation."),
			FailedAssets.Num());

	AssetImportValidator::ShowFailureNotification(Message);
}

#undef LOCTEXT_NAMESPACE
