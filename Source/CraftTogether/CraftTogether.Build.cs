// Copyright Epic Games, Inc. All Rights Reserved.
// CraftTogether - primary game module / composition root. It is the only module allowed to depend on
// CraftWorld + CraftGameplay + CraftUI at the same time; the three of them never see each other.

using UnrealBuildTool;

public class CraftTogether : ModuleRules
{
	public CraftTogether(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput",
			"CraftCore", "CraftWorld", "CraftGameplay", "CraftUI"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
