// Copyright 2026 Ashkan Abedi.

#include "AssetImportValidatorLog.h"
#include "ImportValidationHandler.h"
#include "MessageLogInitializationOptions.h"
#include "MessageLogModule.h"
#include "Modules/ModuleManager.h"

#define LOCTEXT_NAMESPACE "AssetImportValidator"

DEFINE_LOG_CATEGORY(LogAssetImportValidator);

class FAssetImportValidatorModule final : public IModuleInterface
{
public:
	virtual void StartupModule() override
	{
		FMessageLogModule& MessageLogModule = FModuleManager::LoadModuleChecked<FMessageLogModule>("MessageLog");
		FMessageLogInitializationOptions Options;
		Options.bShowFilters = true;
		Options.bAllowClear = true;
		MessageLogModule.RegisterLogListing(AssetImportValidator::MessageLogName, LOCTEXT("MessageLogLabel", "Asset Import Validator"), Options);

		ImportHandler = MakeUnique<FImportValidationHandler>();
		ImportHandler->Register();
	}

	virtual void ShutdownModule() override
	{
		if (ImportHandler)
		{
			ImportHandler->Unregister();
			ImportHandler.Reset();
		}

		if (FModuleManager::Get().IsModuleLoaded("MessageLog"))
		{
			FModuleManager::GetModuleChecked<FMessageLogModule>("MessageLog").UnregisterLogListing(AssetImportValidator::MessageLogName);
		}
	}

private:
	TUniquePtr<FImportValidationHandler> ImportHandler;
};

IMPLEMENT_MODULE(FAssetImportValidatorModule, AssetImportValidator)

#undef LOCTEXT_NAMESPACE
