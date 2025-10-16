// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Screen : ModuleRules
{
	public Screen(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"UMG",        // <-- needed for UUserWidget, UImage, etc.
			"Slate",      // <-- needed for FSlateBrush, widgets
			"SlateCore"   // <-- needed for FSlateBrush internals
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			// add anything else you’re using here
		});
	}
}
