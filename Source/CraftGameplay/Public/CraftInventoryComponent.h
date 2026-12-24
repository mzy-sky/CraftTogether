// CraftGameplay - inventory component: the reference implementation of IItemContainer.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CraftItemTypes.h"
#include "ItemContainer.h"
#include "CraftInventoryComponent.generated.h"

class UDataTable;

/**
 * UCraftInventoryComponent
 * 职责: 挂在任意 Actor 上的通用背包: 维护物品堆叠、容量与堆叠上限, 变更时向事件总线广播 Craft.Inventory.Changed。
 * 生命周期: 随拥有者 Actor 创建销毁; 自身不 Tick; 状态只在 Stacks 里, 不复制到其它系统(唯一所有者)。
 * 数据来源: MaxStack 优先查 ItemDefinitions(FCraftItemDefRow), 查不到回落到 DefaultMaxStack; 容量来自 Capacity。
 * 修改注意: AddItem/RemoveItem 的返回值是实际变化量; 不要在外部直接改 Stacks, 也不要绕过本组件缓存副本。
 */
UCLASS(ClassGroup = (Craft), meta = (BlueprintSpawnableComponent))
class CRAFTGAMEPLAY_API UCraftInventoryComponent : public UActorComponent, public IItemContainer
{
	GENERATED_BODY()

public:
	UCraftInventoryComponent();

	/** Slot limit; 0 means unlimited. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Inventory", meta = (ClampMin = "0"))
	int32 Capacity = 20;

	/** Fallback stack limit used when ItemDefinitions has no row for an item. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Inventory", meta = (ClampMin = "1"))
	int32 DefaultMaxStack = 99;

	/** Optional item definition table (rows must be FCraftItemDefRow). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Inventory")
	TObjectPtr<UDataTable> ItemDefinitions;

	// --- IItemContainer ---
	virtual int32 CountItem(FName ItemId) const override;
	virtual int32 AddItem(const FCraftItemStack& Stack, bool bAllowPartial = true) override;
	virtual int32 RemoveItem(FName ItemId, int32 Amount) override;
	virtual const TArray<FCraftItemStack>& GetAllStacks() const override;
	virtual int32 GetCapacity() const override { return Capacity; }

	/** Stack limit for an item id (table lookup -> DefaultMaxStack). */
	int32 GetMaxStack(FName ItemId) const;

	/** How many more of ItemId could be added right now; MAX_int32 when Capacity is 0 (unlimited). */
	int32 GetFreeSpaceFor(FName ItemId) const;

private:
	/** Stacks owned by this component. Never contains empty entries. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Craft|Inventory", meta = (AllowPrivateAccess = "true"))
	TArray<FCraftItemStack> Stacks;

	/** Broadcast Craft.Inventory.Changed when the world has an event bus. */
	void BroadcastChanged(int32 Delta) const;
};
