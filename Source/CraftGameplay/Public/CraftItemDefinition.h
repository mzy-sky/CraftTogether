// CraftGameplay - item definition row (definitions are data, never code).

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "GameplayTagContainer.h"
#include "CraftItemDefinition.generated.h"

/**
 * FCraftItemDefRow
 * 职责: 物品定义表(DT_Item_Base)的只读行结构: 主键为 RowName(= ItemId), 值全部是静态配置。
 * 生命周期: 随 DataTable 资产存在, 只读; 运行时不要修改。
 * 数据来源: 策划数据表(CSV 导入); 引用 RowName 作为 DefID。
 * 修改注意: 只做加法并给新字段安全默认值; 砍字段需提升数据版本并在 CraftEditor 校验里做迁移。
 */
USTRUCT(BlueprintType)
struct CRAFTGAMEPLAY_API FCraftItemDefRow : public FTableRowBase
{
	GENERATED_BODY()

	/** Localized display name. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FText DisplayName;

	/** Stack limit per slot; <= 0 is treated as 1. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	int32 MaxStack = 99;

	/** Optional category tag, e.g. Craft.Item.Material. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FGameplayTag Category;
};
