// CraftTests - contract tests for UCraftInventoryComponent (Craft.Gameplay.Inventory).

#include "CraftInventoryComponent.h"
#include "CraftItemTypes.h"
#include "Misc/AutomationTest.h"
#include "UObject/StrongObjectPtr.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCraftInventoryTest, "Craft.Gameplay.Inventory",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FCraftInventoryTest::RunTest(const FString& Parameters)
{
	TStrongObjectPtr<UCraftInventoryComponent> Inventory(NewObject<UCraftInventoryComponent>(GetTransientPackage()));

	const FName Wood(TEXT("Item.Test.Wood"));
	const FName Stone(TEXT("Item.Test.Stone"));
	const FName Iron(TEXT("Item.Test.Iron"));
	const FName Unknown(TEXT("Item.Test.Unknown"));

	// --- empty inventory / invalid requests ---
	TestEqual(TEXT("Empty inventory holds nothing"), Inventory->CountItem(Wood), 0);
	TestEqual(TEXT("Adding an empty stack is rejected"), Inventory->AddItem(FCraftItemStack(Wood, 0)), 0);
	TestEqual(TEXT("Adding a stack with no item id is rejected"), Inventory->AddItem(FCraftItemStack(NAME_None, 5)), 0);
	TestEqual(TEXT("Removing from an empty inventory returns 0"), Inventory->RemoveItem(Wood, 1), 0);
	TestEqual(TEXT("Capacity default is 20"), Inventory->GetCapacity(), 20);

	// --- basic add ---
	TestEqual(TEXT("Add 5 wood"), Inventory->AddItem(FCraftItemStack(Wood, 5)), 5);
	TestEqual(TEXT("Count wood after add"), Inventory->CountItem(Wood), 5);
	TestEqual(TEXT("One slot used"), Inventory->GetAllStacks().Num(), 1);

	// --- stacking and overflow into a new slot (DefaultMaxStack = 99) ---
	TestEqual(TEXT("Add 120 wood"), Inventory->AddItem(FCraftItemStack(Wood, 120)), 120);
	TestEqual(TEXT("Total wood is 125"), Inventory->CountItem(Wood), 125);
	TestEqual(TEXT("Wood spans 2 slots"), Inventory->GetAllStacks().Num(), 2);
	TestEqual(TEXT("First wood stack caps at 99"), Inventory->GetAllStacks()[0].Count, 99);
	TestEqual(TEXT("Second wood stack holds the rest"), Inventory->GetAllStacks()[1].Count, 26);

	// --- different item opens a new slot ---
	TestEqual(TEXT("Add 3 stone"), Inventory->AddItem(FCraftItemStack(Stone, 3)), 3);
	TestEqual(TEXT("Three slots used"), Inventory->GetAllStacks().Num(), 3);

	// --- capacity limit + bAllowPartial ---
	Inventory->Capacity = 3;
	TestEqual(TEXT("No slot for iron: strict add rejected"), Inventory->AddItem(FCraftItemStack(Iron, 1), false), 0);
	TestEqual(TEXT("No slot for iron: partial add also rejected"), Inventory->AddItem(FCraftItemStack(Iron, 1), true), 0);
	TestEqual(TEXT("Iron not present"), Inventory->CountItem(Iron), 0);
	TestEqual(TEXT("Strict add fits into existing wood stack (free space 73)"), Inventory->AddItem(FCraftItemStack(Wood, 50), false), 50);
	TestEqual(TEXT("Wood total is 175"), Inventory->CountItem(Wood), 175);
	TestEqual(TEXT("Partial add fills last wood stack only"), Inventory->AddItem(FCraftItemStack(Wood, 100), true), 23);
	TestEqual(TEXT("Wood total is 198"), Inventory->CountItem(Wood), 198);

	// --- remove ---
	TestEqual(TEXT("Remove 30 wood"), Inventory->RemoveItem(Wood, 30), 30);
	TestEqual(TEXT("Wood total is 168"), Inventory->CountItem(Wood), 168);
	TestEqual(TEXT("Remove 3 stone"), Inventory->RemoveItem(Stone, 3), 3);
	TestEqual(TEXT("Stone is gone"), Inventory->CountItem(Stone), 0);
	TestEqual(TEXT("Stone slot was freed"), Inventory->GetAllStacks().Num(), 2);
	TestEqual(TEXT("Removing unknown item returns 0"), Inventory->RemoveItem(Unknown, 5), 0);
	TestEqual(TEXT("Removing more than owned removes what exists"), Inventory->RemoveItem(Wood, 100000), 168);
	TestEqual(TEXT("Inventory is empty again"), Inventory->GetAllStacks().Num(), 0);

	// --- capacity 0 means unlimited ---
	Inventory->Capacity = 0;
	TestEqual(TEXT("Unlimited capacity accepts 300"), Inventory->AddItem(FCraftItemStack(Wood, 300)), 300);
	TestEqual(TEXT("300 wood spans 4 slots"), Inventory->GetAllStacks().Num(), 4);
	TestEqual(TEXT("Unlimited free space reports MAX_int32"), Inventory->GetFreeSpaceFor(Wood), MAX_int32);

	return true;
}
