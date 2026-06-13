// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ClaudeProject : ModuleRules
{
	public ClaudeProject(ReadOnlyTargetRules Target) : base(Target)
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
			"ClaudeProject",
			"ClaudeProject/Shared",
			"ClaudeProject/Variant_Platforming",
			"ClaudeProject/Variant_Platforming/Animation",
			"ClaudeProject/Variant_Combat",
			"ClaudeProject/Variant_Combat/AI",
			"ClaudeProject/Variant_Combat/Animation",
			"ClaudeProject/Variant_Combat/Gameplay",
			"ClaudeProject/Variant_Combat/Interfaces",
			"ClaudeProject/Variant_Combat/UI",
			"ClaudeProject/Variant_SideScrolling",
			"ClaudeProject/Variant_SideScrolling/AI",
			"ClaudeProject/Variant_SideScrolling/Gameplay",
			"ClaudeProject/Variant_SideScrolling/Interfaces",
			"ClaudeProject/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
