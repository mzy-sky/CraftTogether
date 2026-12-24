// CraftGameplay - inventory component implementation.

#include "CraftInventoryComponent.h"
#include "CraftGameplay.h"
#include "CraftItemDefinition.h"
#include "CraftEvent.h"
#include "CraftEventBus.h"
#include "Engine/DataTable.h"
#include "Engine/World.h"

namespace
{
	const FGameplayTag& InventoryChangedTag()
	{
		static const FGameplayTag Tag = FGameplayTag::RequestGameplayTag(FName(TEXT("Craft.Inventory.Changed")), false);
		return Tag;
	}
}

UCraftInventoryComponent::UCraftInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

int32 UCraftInventoryComponent::GetMaxStack(FName ItemId) const
{
	if (ItemDefinitions != nullptr)
	{
		if (const FCraftItemDefRow* Row = ItemDefinitions->FindRow<FCraftItemDefRow>(ItemId, TEXT("CraftInventory")))
		{
			return FMath::Max(1, Row->MaxStack);
		}
	}
	return FMath::Max(1, DefaultMaxStack);
}

int32 UCraftInventoryComponent::CountItem(FName ItemId) const
{
	if (ItemId.IsNone())
	{
		return 0;
	}

	int32 Total = 0;
	for (const FCraftItemStack& Stack : Stacks)
	{
		if (Stack.ItemId == ItemId)
		{
			Total += Stack.Count;
		}
	}
	return Total;
}

int32 UCraftInventoryComponent::GetFreeSpaceFor(FName ItemId) const
{
	if (ItemId.IsNone() || Capacity == 0)
	{
		return MAX_int32;
	}

	const int32 MaxStack = GetMaxStack(ItemId);
	int32 FreeSpace = 0;
	for (const FCraftItemStack& Stack : Stacks)
	{
		if (Stack.ItemId == ItemId)
		{
			FreeSpace += FMath::Max(0, MaxStack - Stack.Count);
		}
	}
	const int32 FreeSlots = FMath::Max(0, Capacity - Stacks.Num());
	FreeSpace += FreeSlots * MaxStack;
	return FreeSpace;
}

int32 UCraftInventoryComponent::AddItem(const FCraftItemStack& Stack, bool bAllowPartial)
{
	if (Stack.IsEmpty())
	{
		return 0;
	}

	// Hard mode: the whole request must fit, otherwise nothing changes at all.
	if (!bAllowPartial && Stack.Count > GetFreeSpaceFor(Stack.ItemId))
	{
		return 0;
	}

	const int32 MaxStack = GetMaxStack(Stack.ItemId);
	int32 Remaining = Stack.Count;

	// 1) Top up existing stacks of the same item first.
	for (FCraftItemStack& Existing : Stacks)
	{
		if (Remaining <= 0)
		{
			break;
		}
		if (Existing.ItemId == Stack.ItemId && Existing.Count < MaxStack)
		{
			const int32 Take = FMath::Min(MaxStack - Existing.Count, Remaining);
			Existing.Count += Take;
			Remaining -= Take;
		}
	}

	// 2) Open new stacks while slots are available.
	while (Remaining > 0 && (Capacity == 0 || Stacks.Num() < Capacity))
	{
		const int32 NewCount = FMath::Min(MaxStack, Remaining);
		Stacks.Add(FCraftItemStack(Stack.ItemId, NewCount));
		Remaining -= NewCount;
	}

	const int32 Added = Stack.Count - Remaining;
	if (Added > 0)
	{
		BroadcastChanged(Added);
	}
	return Added;
}

int32 UCraftInventoryComponent::RemoveItem(FName ItemId, int32 Amount)
{
	if (ItemId.IsNone() || Amount <= 0)
	{
		return 0;
	}

	int32 Remaining = Amount;
	int32 Removed = 0;

	// Drain from the end so partial stacks at the front stay full as long as possible.
	for (int32 Index = Stacks.Num() - 1; Index >= 0 && Remaining > 0; --Index)
	{
		FCraftItemStack& Stack = Stacks[Index];
		if (Stack.ItemId != ItemId)
		{
			continue;
		}

		const int32 Take = FMath::Min(Stack.Count, Remaining);
		Stack.Count -= Take;
		Remaining -= Take;
		Removed += Take;

		if (Stack.Count <= 0)
		{
			Stacks.RemoveAt(Index);
		}
	}

	if (Removed > 0)
	{
		BroadcastChanged(-Removed);
	}
	return Removed;
}

const TArray<FCraftItemStack>& UCraftInventoryComponent::GetAllStacks() const
{
	return Stacks;
}

void UCraftInventoryComponent::BroadcastChanged(int32 Delta) const
{
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}

	UCraftEventBus* Bus = World->GetSubsystem<UCraftEventBus>();
	if (Bus == nullptr)
	{
		return;
	}

	const FGameplayTag& Tag = InventoryChangedTag();
	if (!Tag.IsValid())
	{
		UE_LOG(LogCraftGameplay, Warning, TEXT("Craft.Inventory.Changed tag is not registered; change event skipped."));
		return;
	}

	FCraftEvent Event(Tag);
	Event.Source = const_cast<UCraftInventoryComponent*>(this);
	Event.Amount = Delta;
	Bus->Publish(Event);
}
