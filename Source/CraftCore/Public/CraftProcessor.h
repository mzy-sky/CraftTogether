// CraftCore - crafting evaluation contract shared by the five processors (assemble / smelt / alchemy / talisman / modify).

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CraftItemTypes.h"
#include "ItemContainer.h"
#include "RecipeTypes.h"
#include "CraftProcessor.generated.h"

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class UCraftProcessor : public UInterface
{
	GENERATED_BODY()
};

/**
 * ICraftProcessor
 * 职责: 制造求值契约; 普通合成/冶炼/炼丹/制符/改装各一个实现, 配方格式完全一致。
 * 生命周期: 由持有方(组件/子系统)创建并持有; 实现应无状态、可重复调用, 不缓存容器内容。
 * 数据来源: 入参为只读配方 + IItemContainer 容器接口; 产出通过容器写回。
 * 修改注意: Process 必须事务性(全成或全不成), 失败不得留下半成品或吞掉材料;
 *           需要新玩法时新增实现而不是往接口里加方法。
 */
class CRAFTCORE_API ICraftProcessor
{
	GENERATED_BODY()

public:
	/** Cheap, side-effect free feasibility check: inputs available and recipe well-formed. */
	virtual bool CanProcess(const FCraftRecipe& Recipe, const IItemContainer& Container) const = 0;

	/**
	 * Apply the recipe transactionally: consume all inputs, produce all outputs.
	 * @return true only when every input was consumed and every output fully added; otherwise nothing changed.
	 */
	virtual bool Process(const FCraftRecipe& Recipe, IItemContainer& Container) = 0;
};
