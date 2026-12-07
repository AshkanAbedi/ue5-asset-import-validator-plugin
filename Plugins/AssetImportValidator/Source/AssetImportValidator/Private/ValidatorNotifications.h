// Copyright 2026 Ashkan Abedi.

#pragma once

#include "CoreMinimal.h"

namespace AssetImportValidator
{
	/** Shows a failure notification with a link to the plugin's Message Log page. Does nothing when running headless. */
	void ShowFailureNotification(const FText& Message);
}
