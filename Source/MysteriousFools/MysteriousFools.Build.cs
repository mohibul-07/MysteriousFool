// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class MysteriousFools : ModuleRules
{
	public MysteriousFools(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"MysteriousFools",
			"MysteriousFools/Variant_Platforming",
			"MysteriousFools/Variant_Platforming/Animation",
			"MysteriousFools/Variant_Combat",
			"MysteriousFools/Variant_Combat/AI",
			"MysteriousFools/Variant_Combat/Animation",
			"MysteriousFools/Variant_Combat/Gameplay",
			"MysteriousFools/Variant_Combat/Interfaces",
			"MysteriousFools/Variant_Combat/UI",
			"MysteriousFools/Variant_SideScrolling",
			"MysteriousFools/Variant_SideScrolling/AI",
			"MysteriousFools/Variant_SideScrolling/Gameplay",
			"MysteriousFools/Variant_SideScrolling/Interfaces",
			"MysteriousFools/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
