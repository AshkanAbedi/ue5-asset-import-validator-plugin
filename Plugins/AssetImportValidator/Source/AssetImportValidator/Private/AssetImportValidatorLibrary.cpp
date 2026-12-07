// Copyright 2026 Ashkan Abedi.

#include "AssetImportValidatorLibrary.h"

#include "AssetRules.h"

#define LOCTEXT_NAMESPACE "AssetImportValidator"

TArray<FText> UAssetImportValidatorLibrary::ValidateAsset(UObject* Asset)
{
	TArray<FText> Errors;

	if (!Asset)
	{
		Errors.Add(LOCTEXT("NoAsset", "No asset was given to validate."));
		return Errors;
	}

	AssetImportValidator::ValidateAsset(*Asset, Errors);
	return Errors;
}

#undef LOCTEXT_NAMESPACE
