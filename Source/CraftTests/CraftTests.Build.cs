// CraftTests - automated tests (deterministic world-gen contracts, crafting evaluation, save round-trips).
// Module type is DeveloperTool: built for editor/development configurations, never shipped.

using UnrealBuildTool;

public class CraftTests : ModuleRules
{
	public CraftTests(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "GameplayTags", "CraftCore", "CraftWorld", "CraftGameplay" });

		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
