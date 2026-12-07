// Copyright 2026 Ashkan Abedi.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "AssetImportValidatorLibrary.generated.h"

/** Lets Blueprints, Editor Utility Widgets and Python run the plugin's rules on an asset. */
UCLASS()
class ASSETIMPORTVALIDATOR_API UAssetImportValidatorLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Checks an asset against the rules in Project Settings > Plugins > Asset Import Validator.
	 * Assets of a type with no rules always pass.
	 * @param Asset  The asset to check.
	 * @return One message per broken rule; empty when the asset passes.
	 */
	UFUNCTION(BlueprintCallable, Category = "Asset Import Validator")
	static TArray<FText> ValidateAsset(UObject* Asset);
};
