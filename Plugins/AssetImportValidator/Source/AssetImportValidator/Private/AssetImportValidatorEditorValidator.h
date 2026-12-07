// Copyright 2026 Ashkan Abedi.

#pragma once

#include "CoreMinimal.h"
#include "EditorValidatorBase.h"
#include "AssetImportValidatorEditorValidator.generated.h"

/**
 * Runs the plugin's rules inside Unreal's Data Validation (right-click > Asset Actions > Validate,
 * Tools > Validate Data, validate on save, and changelist validation). Data Validation finds it
 * automatically; it needs no registration.
 */
UCLASS()
class UAssetImportValidatorEditorValidator : public UEditorValidatorBase
{
	GENERATED_BODY()

public:
	UAssetImportValidatorEditorValidator();

	virtual bool CanValidateAsset_Implementation(const FAssetData& InAssetData, UObject* InObject, FDataValidationContext& InContext) const override;
	virtual EDataValidationResult ValidateLoadedAsset_Implementation(const FAssetData& InAssetData, UObject* InAsset, FDataValidationContext& Context) override;
};
