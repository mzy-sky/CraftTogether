// CraftGameplay - items, crafting (smelt/alchemy/talisman/modification), building, character, combat.
// Layer rule: CraftGameplay depends only on CraftCore; it must never include CraftWorld or CraftUI.

using UnrealBuildTool;

public class CraftGameplay : ModuleRules
{
	public CraftGameplay(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "GameplayTags", "CraftCore" });

		PrivateDependencyModuleNames.AddRange(new string[] { "InputCore", "EnhancedInput" });
	}
}
