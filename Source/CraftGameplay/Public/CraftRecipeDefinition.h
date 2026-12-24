// CraftGameplay - recipe definition row (definitions are data, never code).

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "RecipeTypes.h"
#include "CraftRecipeDefinition.generated.h"

/**
 * FCraftRecipeRow
 * 职责: 配方表(DT_Recipe_Base)的只读行结构: 输入 / 输出 / 基础耗时; RowName 即 RecipeId。
 * 生命周期: 随 DataTable 资产存在, 只读; 运行时用 ToRecipe 转成 FCraftRecipe 值再交给处理器。
 * 数据来源: 策划数据表(CSV 导入); Inputs/Outputs 的 ItemId 引用物品定义表主键。
 * 修改注意: 字段只增不减; 新增处理参数(温度/时辰/品质门槛)优先加在行上并给安全默认值。
 */
USTRUCT(BlueprintType)
struct CRAFTGAMEPLAY_API FCraftRecipeRow : public FTableRowBase
{
	GENERATED_BODY()

	/** Items consumed by one craft. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Recipe")
	TArray<FCraftIngredient> Inputs;

	/** Items produced by one craft. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Recipe")
	TArray<FCraftItemStack> Outputs;

	/** Base time in seconds. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Recipe", meta = (ClampMin = "0"))
	float CraftSeconds = 1.0f;

	/** Convert this row into the value type consumed by ICraftProcessor; RecipeId comes from the row name. */
	FCraftRecipe ToRecipe(FName RecipeId) const;
};
