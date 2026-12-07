// Copyright 2026 Ashkan Abedi.

using UnrealBuildTool;

public class AssetImportValidator : ModuleRules
{
	public AssetImportValidator(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"DeveloperSettings"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"UnrealEd",
			"DataValidation",
			"MessageLog",
			"Slate",
			"SlateCore"
		});
	}
}
