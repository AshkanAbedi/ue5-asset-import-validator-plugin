// Copyright 2026 Ashkan Abedi.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "AssetImportValidatorSettings.generated.h"

/** What happens when a newly imported asset breaks a rule. */
UENUM()
enum class EAssetImportFailureAction : uint8
{
	/** Write the problems to the Output Log and the Message Log only. */
	LogOnly UMETA(DisplayName = "Log only"),

	/** Log the problems and show an editor notification. */
	Warn UMETA(DisplayName = "Log and notify"),

	/** Log, notify, and delete the asset. Re-imports of existing assets are never deleted. */
	DeleteAsset UMETA(DisplayName = "Log, notify and delete the asset")
};

/** Project Settings > Plugins > Asset Import Validator. Saved to Config/DefaultEditor.ini. */
UCLASS(config = Editor, defaultconfig, meta = (DisplayName = "Asset Import Validator"))
class ASSETIMPORTVALIDATOR_API UAssetImportValidatorSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UAssetImportValidatorSettings();

	static const UAssetImportValidatorSettings& Get() { return *GetDefault<UAssetImportValidatorSettings>(); }

	/** Check assets as soon as they are imported or re-imported. */
	UPROPERTY(config, EditAnywhere, Category = "Import")
	bool bValidateOnImport = true;

	/** What to do when an imported asset breaks a rule. */
	UPROPERTY(config, EditAnywhere, Category = "Import", meta = (EditCondition = "bValidateOnImport"))
	EAssetImportFailureAction ImportFailureAction = EAssetImportFailureAction::Warn;

	/** Run the same rules when assets are checked with Data Validation (Validate Assets, on save, on submit). */
	UPROPERTY(config, EditAnywhere, Category = "Data Validation")
	bool bValidateWithDataValidation = true;

	/** Texture asset names must start with this prefix (case-sensitive). Leave empty to skip the check. */
	UPROPERTY(config, EditAnywhere, Category = "Textures")
	FString RequiredTexturePrefix = TEXT("T_");

	/** Source image size every texture must have, in pixels. Set either axis to 0 to skip the check. */
	UPROPERTY(config, EditAnywhere, Category = "Textures", meta = (ClampMin = "0"))
	FIntPoint RequiredTextureSize = FIntPoint(1024, 1024);
};
