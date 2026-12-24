// CraftWorld - world generation, chunk streaming, biome/ecology and the spirit-qi field.
// Layer rule: CraftWorld depends only on CraftCore; it must never include CraftGameplay or CraftUI.

using UnrealBuildTool;

public class CraftWorld : ModuleRules
{
	public CraftWorld(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "CraftCore" });

		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
