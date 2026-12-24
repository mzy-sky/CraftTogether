// CraftEditor - editor-only tooling: asset naming/poly budget validation, data-table integrity checks, Blender import helpers.
// Never shipped: module type is Editor, so it is compiled for editor targets only.

using UnrealBuildTool;

public class CraftEditor : ModuleRules
{
	public CraftEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "CraftCore" });

		PrivateDependencyModuleNames.AddRange(new string[] { "UnrealEd", "AssetTools", "Slate", "SlateCore", "GameplayTags", "CraftGameplay" });
	}
}
