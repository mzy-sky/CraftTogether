// CraftCore - container contract: inventory, chests, furnace input slots and any future storage implement it.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CraftItemTypes.h"
#include "ItemContainer.generated.h"

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class UItemContainer : public UInterface
{
	GENERATED_BODY()
};

/**
 * IItemContainer
 * 职责: 物品容器的统一读写契约; 交互者/UI/制造处理器只认这个接口, 不认具体容器实现。
 * 生命周期: 由组件实现(如 UCraftInventoryComponent); 调用方每次经 FindComponentByClass 获取, 不长期缓存裸指针。
 * 数据来源: 实现方内部维护 FCraftItemStack 列表; 数量上限与堆叠上限由实现方决定。
 * 修改注意: Add/Remove 返回“实际发生变化的数量”, 调用方必须据此判断成败; 不要假设一次调用全会成功。
 */
class CRAFTCORE_API IItemContainer
{
	GENERATED_BODY()

public:
	/** Total count of ItemId across all stacks. */
	virtual int32 CountItem(FName ItemId) const = 0;

	/**
	 * Try to add a stack.
	 * @param Stack        item id + requested count
	 * @param bAllowPartial when false the whole stack must fit, otherwise nothing is added
	 * @return number of items actually added (0 on failure); never exceeds Stack.Count
	 */
	virtual int32 AddItem(const FCraftItemStack& Stack, bool bAllowPartial = true) = 0;

	/**
	 * Try to remove items.
	 * @return number of items actually removed (0 when nothing was owned)
	 */
	virtual int32 RemoveItem(FName ItemId, int32 Amount) = 0;

	/** Read-only view of all stacks (may contain gaps, never empty stacks). */
	virtual const TArray<FCraftItemStack>& GetAllStacks() const = 0;

	/** Slot limit; 0 means unlimited. */
	virtual int32 GetCapacity() const = 0;
};
