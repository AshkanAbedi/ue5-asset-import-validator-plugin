// Copyright 2026 Ashkan Abedi.

#pragma once

#include "CoreMinimal.h"
#include "Engine/TimerHandle.h"
#include "UObject/WeakObjectPtr.h"

class UFactory;

/**
 * Checks assets as they are imported. Listens to UImportSubsystem::OnAssetPostImport, which both
 * the legacy factories and Interchange broadcast, so every import path is covered.
 *
 * Problems are logged straight away. The notification, and the deletion when it is turned on, wait
 * for the next editor tick so a multi-file import produces one notification and no asset is
 * deleted while its importer is still running.
 */
class FImportValidationHandler
{
public:
	void Register();
	void Unregister();

private:
	struct FFailedImport
	{
		TWeakObjectPtr<UObject> Asset;
		bool bDelete = false;
		bool bIsReimport = false;
	};

	void BindToImportSubsystem();
	void HandleAssetPostImport(UFactory* Factory, UObject* Asset);
	void HandleAssetReimport(UObject* Asset);
	void ScheduleFlush();
	void Flush();

	TArray<FFailedImport> PendingFailures;

	/** Re-imports reported before their post-import event (Interchange's order). Cleared on flush. */
	TSet<TWeakObjectPtr<UObject>> RecentReimports;

	FTimerHandle FlushTimer;
	FDelegateHandle PostImportHandle;
	FDelegateHandle ReimportHandle;
	FDelegateHandle PostEngineInitHandle;
};
