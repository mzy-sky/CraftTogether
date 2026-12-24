// CraftCore - plain item stack value type shared by containers, UI and gameplay.

#pragma once

#include "CoreMinimal.h"
#include "CraftItemTypes.generated.h"

/**
 * FCraftItemStack
 * 职责: 物品堆叠的纯数据表示: 定义 ID + 数量; 不持有任何指向定义或资产的指针。
 * 生命周期: 值类型, 随容器/事件按值拷贝。
 * 数据来源: ItemId 对应数据表主键(DefID); Count 为运行时数量。
 * 修改注意: 只增字段, 不改语义; 品质/词条等实例属性属于后续实例层, 不要塞进这里。
 */
USTRUCT(BlueprintType)
struct CRAFTCORE_API FCraftItemStack
{
	GENERATED_BODY()

	/** Definition id (primary key in the item definition table). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Item")
	FName ItemId;

	/** Number of items in this stack. Always > 0 for a valid stack. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Item")
	int32 Count = 0;

	FCraftItemStack() = default;

	FCraftItemStack(FName InItemId, int32 InCount)
		: ItemId(InItemId)
		, Count(InCount)
	{
	}

	bool IsEmpty() const
	{
		return ItemId.IsNone() || Count <= 0;
	}
};
