// Copyright 2026 Ashkan Abedi.

#pragma once

#include "CoreMinimal.h"

/**
 * The checks themselves. The import hook, the Data Validation validator and the Blueprint/Python
 * library all call into here, so every entry point applies exactly the same rules.
 */
namespace AssetImportValidator
{
	/** True when at least one rule applies to this kind of asset. */
	bool HasRulesFor(const UObject* Asset);

	/** Adds one message to OutErrors per broken rule. Returns true when the asset passes every rule. */
	bool ValidateAsset(const UObject& Asset, TArray<FText>& OutErrors);
}
