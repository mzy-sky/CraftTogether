// CraftUI - HUD, menus and view-models. Pure C++ UMG; reads only snapshots projected through CraftCore.
// Layer rule: CraftUI depends only on CraftCore (+ engine UI modules); it must never include CraftWorld or CraftGameplay.

using UnrealBuildTool;

public class CraftUI : ModuleRules
{
	public CraftUI(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "CraftCore", "UMG", "Slate", "SlateCore" });

		PrivateDependencyModuleNames.AddRange(new string[] { "InputCore" });
	}
}
