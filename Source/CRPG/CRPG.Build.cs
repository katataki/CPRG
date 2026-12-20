// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class CRPG : ModuleRules
{
	public CRPG(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"NavigationSystem",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"Niagara",
			"UMG",
			"Slate",
			"SlateCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { "Asio" });
		PrivateDefinitions.Add("WIN32_LEAN_AND_MEAN");
		PrivateDefinitions.Add("NOMINMAX");
		PublicIncludePaths.AddRange(new string[] {
			"CRPG",
			"CRPG/Variant_Strategy",
			"CRPG/Variant_Strategy/UI",
			"CRPG/Variant_TwinStick",
			"CRPG/Variant_TwinStick/AI",
			"CRPG/Variant_TwinStick/Gameplay",
			"CRPG/Variant_TwinStick/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
