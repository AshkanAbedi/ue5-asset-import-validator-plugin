// Copyright 2026 Ashkan Abedi.

#include "AssetImportValidatorEditorValidator.h"

#include "AssetImportValidatorSettings.h"
#include "AssetRules.h"

UAssetImportValidatorEditorValidator::UAssetImportValidatorEditorValidator()
{
	bIsEnabled = true;
}

bool UAssetImportValidatorEditorValidator::CanValidateAsset_Implementation(const FAssetData& InAssetData, UObject* InObject, FDataValidationContext& InContext) const
{
	return UAssetImportValidatorSettings::Get().bValidateWithDataValidation && AssetImportValidator::HasRulesFor(InObject);
}

EDataValidationResult UAssetImportValidatorEditorValidator::ValidateLoadedAsset_Implementation(const FAssetData& InAssetData, UObject* InAsset, FDataValidationContext& Context)
{
	TArray<FText> Errors;
	if (AssetImportValidator::ValidateAsset(*InAsset, Errors))
	{
		AssetPasses(InAsset);
	}
	else
	{
		for (const FText& Error : Errors)
		{
			AssetFails(InAsset, Error);
		}
	}

	return GetValidationResult();
}
