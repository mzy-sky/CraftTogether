// Copyright Epic Games, Inc. All Rights Reserved.
// CraftTogether - editor target rules (used by the editor binary and for compiling the game module inside the editor).

using UnrealBuildTool;
using System.Collections.Generic;

public class CraftTogetherEditorTarget : TargetRules
{
	public CraftTogetherEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V8;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
		ExtraModuleNames.Add("CraftTogether");
	}
}
