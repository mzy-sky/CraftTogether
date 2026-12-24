// CraftTests - contract tests for UCraftAssembleProcessor (Craft.Gameplay.Assemble).

#include "CraftAssembleProcessor.h"
#include "CraftInventoryComponent.h"
#include "CraftItemTypes.h"
#include "CraftRecipeDefinition.h"
#include "Misc/AutomationTest.h"
#include "UObject/StrongObjectPtr.h"

namespace
{
	FCraftRecipe MakePlankRecipe()
	{
		FCraftRecipe Recipe;
		Recipe.RecipeId = FName(TEXT("Recipe.Test.Plank"));
		Recipe.Inputs = { FCraftIngredient(FName(TEXT("Item.Test.Wood")), 4), FCraftIngredient(FName(TEXT("Item.Test.Stone")), 2) };
		Recipe.Outputs = { FCraftItemStack(FName(TEXT("Item.Test.Plank")), 2) };
		Recipe.CraftSeconds = 2.0f;
		return Recipe;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCraftAssembleTest, "Craft.Gameplay.Assemble",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FCraftAssembleTest::RunTest(const FString& Parameters)
{
	const FName Wood(TEXT("Item.Test.Wood"));
	const FName Stone(TEXT("Item.Test.Stone"));
	const FName Plank(TEXT("Item.Test.Plank"));
	const FName Gear(TEXT("Item.Test.Gear"));

	TStrongObjectPtr<UCraftInventoryComponent> Inventory(NewObject<UCraftInventoryComponent>(GetTransientPackage()));
	TStrongObjectPtr<UCraftAssembleProcessor> Processor(NewObject<UCraftAssembleProcessor>(GetTransientPackage()));

	Inventory->AddItem(FCraftItemStack(Wood, 10));
	Inventory->AddItem(FCraftItemStack(Stone, 5));

	// --- happy path ---
	const FCraftRecipe PlankRecipe = MakePlankRecipe();
	TestTrue(TEXT("CanProcess: materials present"), Processor->CanProcess(PlankRecipe, *Inventory));
	TestTrue(TEXT("Process: succeeds"), Processor->Process(PlankRecipe, *Inventory));
	TestEqual(TEXT("Wood 10 - 4 = 6"), Inventory->CountItem(Wood), 6);
	TestEqual(TEXT("Stone 5 - 2 = 3"), Inventory->CountItem(Stone), 3);
	TestEqual(TEXT("Plank 0 + 2 = 2"), Inventory->CountItem(Plank), 2);
	TestEqual(TEXT("Three stacks after craft"), Inventory->GetAllStacks().Num(), 3);

	// --- missing material: no change ---
	FCraftRecipe TooMuchWood = PlankRecipe;
	TooMuchWood.Inputs[0].Count = 7; // only 6 wood left
	TestFalse(TEXT("CanProcess: not enough wood"), Processor->CanProcess(TooMuchWood, *Inventory));
	TestFalse(TEXT("Process: fails without enough material"), Processor->Process(TooMuchWood, *Inventory));
	TestEqual(TEXT("Wood unchanged after failed craft"), Inventory->CountItem(Wood), 6);
	TestEqual(TEXT("Plank unchanged after failed craft"), Inventory->CountItem(Plank), 2);

	// --- output cannot fit: inputs must be rolled back ---
	Inventory->Capacity = 3; // every slot is occupied (Wood / Stone / Plank)
	FCraftRecipe GearRecipe;
	GearRecipe.Inputs = { FCraftIngredient(Wood, 1) };
	GearRecipe.Outputs = { FCraftItemStack(Gear, 1) };
	TestTrue(TEXT("CanProcess: gear recipe is feasible on paper"), Processor->CanProcess(GearRecipe, *Inventory));
	TestFalse(TEXT("Process: fails when output has no room"), Processor->Process(GearRecipe, *Inventory));
	TestEqual(TEXT("Wood rolled back to 6"), Inventory->CountItem(Wood), 6);
	TestEqual(TEXT("No gear was added"), Inventory->CountItem(Gear), 0);
	TestEqual(TEXT("Slot count unchanged"), Inventory->GetAllStacks().Num(), 3);

	// --- same failure with a multi-output recipe: first output must be undone too ---
	Inventory->Capacity = 3;
	Inventory->RemoveItem(Plank, 2); // frees one slot for exactly one of the two outputs
	Inventory->Capacity = 3;        // slots now: Wood, Stone, (free)
	FCraftRecipe TwoOutputs;
	TwoOutputs.Inputs = { FCraftIngredient(Wood, 2) };
	TwoOutputs.Outputs = { FCraftItemStack(Plank, 1), FCraftItemStack(Gear, 1) };
	const int32 StacksBefore = Inventory->GetAllStacks().Num();
	TestFalse(TEXT("Process: second output cannot fit"), Processor->Process(TwoOutputs, *Inventory));
	TestEqual(TEXT("Wood restored after partial production"), Inventory->CountItem(Wood), 6);
	TestEqual(TEXT("First output undone"), Inventory->CountItem(Plank), 0);
	TestEqual(TEXT("Second output not added"), Inventory->CountItem(Gear), 0);
	TestEqual(TEXT("Stack count restored"), Inventory->GetAllStacks().Num(), StacksBefore);

	// --- malformed recipes are rejected ---
	FCraftRecipe Empty;
	TestFalse(TEXT("CanProcess: empty recipe rejected"), Processor->CanProcess(Empty, *Inventory));

	FCraftRecipe BadOutput = GearRecipe;
	BadOutput.Outputs = { FCraftItemStack(Gear, 0) };
	TestFalse(TEXT("CanProcess: zero-count output rejected"), Processor->CanProcess(BadOutput, *Inventory));

	FCraftRecipe BadInput = GearRecipe;
	BadInput.Inputs = { FCraftIngredient(Wood, 0) };
	TestFalse(TEXT("CanProcess: zero-count input rejected"), Processor->CanProcess(BadInput, *Inventory));

	// --- data row conversion ---
	FCraftRecipeRow Row;
	Row.Inputs = { FCraftIngredient(Wood, 3) };
	Row.Outputs = { FCraftItemStack(Plank, 1) };
	Row.CraftSeconds = 0.5f;
	const FCraftRecipe FromRow = Row.ToRecipe(FName(TEXT("Recipe.Test.FromRow")));
	TestTrue(TEXT("ToRecipe copies id"), FromRow.RecipeId == FName(TEXT("Recipe.Test.FromRow")));
	TestTrue(TEXT("ToRecipe copies inputs"), FromRow.Inputs.Num() == 1 && FromRow.Inputs[0].Count == 3);
	TestTrue(TEXT("ToRecipe copies outputs"), FromRow.Outputs.Num() == 1 && FromRow.Outputs[0].ItemId == Plank);
	TestTrue(TEXT("ToRecipe copies seconds"), FMath::IsNearlyEqual(FromRow.CraftSeconds, 0.5f));

	return true;
}
