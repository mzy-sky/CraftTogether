// CraftCore - foundation layer of CraftTogether.
// Owns: shared data types, gameplay interfaces (UInteractable, UItemContainer, UCraftProcessor, USaveable),
//       the event-bus contract, save contract and the data registry.
// Rule: CraftCore must never depend on CraftWorld / CraftGameplay / CraftUI / CraftEditor.

using UnrealBuildTool;

public class CraftCore : ModuleRules
{
	public CraftCore(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "GameplayTags" });

		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
