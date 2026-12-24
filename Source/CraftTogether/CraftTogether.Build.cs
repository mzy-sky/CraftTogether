// Copyright Epic Games, Inc. All Rights Reserved.
// CraftTogether primary game module. Dependencies will be trimmed/split into CraftCore/CraftWorld/CraftGameplay/CraftUI in M0.

using UnrealBuildTool;

public class CraftTogether : ModuleRules
{
	public CraftTogether(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });

		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
