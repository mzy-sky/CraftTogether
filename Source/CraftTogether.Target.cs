// Copyright Epic Games, Inc. All Rights Reserved.
// CraftTogether - game target rules. Skeleton mirrors the engine's TP_Blank template.

using UnrealBuildTool;
using System.Collections.Generic;

public class CraftTogetherTarget : TargetRules
{
	public CraftTogetherTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V8;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
		ExtraModuleNames.Add("CraftTogether");
	}
}
