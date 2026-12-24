// CraftCore - recipe value types shared by processors, data rows and tests.

#pragma once

#include "CoreMinimal.h"
#include "CraftItemTypes.h"
#include "RecipeTypes.generated.h"

/** FCraftIngredient: one input line of a recipe. */
USTRUCT(BlueprintType)
struct CRAFTCORE_API FCraftIngredient
{
	GENERATED_BODY()

	/** Item definition id consumed. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Recipe")
	FName ItemId;

	/** Amount consumed; must be > 0. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Recipe", meta = (ClampMin = "1"))
	int32 Count = 1;

	FCraftIngredient() = default;

	FCraftIngredient(FName InItemId, int32 InCount)
		: ItemId(InItemId)
		, Count(InCount)
	{
	}
};

/**
 * FCraftRecipe
 * 职责: 制造配方的纯数据表达: 输入清单 + 输出清单 + 基础耗时。
 * 生命周期: 值类型; 由数据表行(FCraftRecipeRow::ToRecipe)转换或在测试中直接构造, 按值传给 ICraftProcessor。
 * 数据来源: RecipeId 为 DefID(数据表 RowName); Inputs / Outputs 引用 ItemId。
 * 修改注意: 条件/成功率等扩展字段加在这里; 不要把某个处理器特有的逻辑塞进配方结构。
 */
USTRUCT(BlueprintType)
struct CRAFTCORE_API FCraftRecipe
{
	GENERATED_BODY()

	/** Definition id of this recipe (table row name). Empty for ad-hoc test recipes. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Recipe")
	FName RecipeId;

	/** Items consumed. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Recipe")
	TArray<FCraftIngredient> Inputs;

	/** Items produced. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Recipe")
	TArray<FCraftItemStack> Outputs;

	/** Base crafting time in seconds (interpreted by the processor, not by this struct). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Recipe", meta = (ClampMin = "0"))
	float CraftSeconds = 1.0f;
};
