// Copyright 2026 Ashkan Abedi.

#include "AssetRules.h"

#include "AssetImportValidatorSettings.h"
#include "Engine/Texture2D.h"

#define LOCTEXT_NAMESPACE "AssetImportValidator"

namespace AssetImportValidator
{
	namespace
	{
		void ValidateTexture(const UTexture2D& Texture, const UAssetImportValidatorSettings& Settings, TArray<FText>& OutErrors)
		{
			const FString Name = Texture.GetName();

			const FString& Prefix = Settings.RequiredTexturePrefix;
			if (!Prefix.IsEmpty() && !Name.StartsWith(Prefix, ESearchCase::CaseSensitive))
			{
				OutErrors.Add(FText::Format(
					LOCTEXT("TexturePrefix", "Texture name '{0}' must start with '{1}'."),
					FText::FromString(Name), FText::FromString(Prefix)));
			}

			// Check the imported source image rather than the platform data: right after import the
			// platform data may still be compiling, and it is changed by LOD bias and max texture size.
			const FIntPoint Required = Settings.RequiredTextureSize;
			if (Required.X > 0 && Required.Y > 0 && Texture.Source.IsValid())
			{
				const FIntPoint Size = Texture.Source.GetLogicalSize();
				if (Size != Required)
				{
					OutErrors.Add(FText::Format(
						LOCTEXT("TextureSize", "Texture '{0}' is {1}; it must be {2}."),
						FText::FromString(Name),
						FText::FromString(FString::Printf(TEXT("%dx%d"), Size.X, Size.Y)),
						FText::FromString(FString::Printf(TEXT("%dx%d"), Required.X, Required.Y))));
				}
			}
		}
	}

	bool HasRulesFor(const UObject* Asset)
	{
		return Asset && Asset->IsA<UTexture2D>();
	}

	bool ValidateAsset(const UObject& Asset, TArray<FText>& OutErrors)
	{
		const int32 NumErrorsBefore = OutErrors.Num();
		const UAssetImportValidatorSettings& Settings = UAssetImportValidatorSettings::Get();

		if (const UTexture2D* Texture = Cast<UTexture2D>(&Asset))
		{
			ValidateTexture(*Texture, Settings, OutErrors);
		}

		return OutErrors.Num() == NumErrorsBefore;
	}
}

#undef LOCTEXT_NAMESPACE
