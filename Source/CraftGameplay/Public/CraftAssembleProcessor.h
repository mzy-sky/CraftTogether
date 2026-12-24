// CraftGameplay - the first ICraftProcessor: plain assembly (consume inputs, produce outputs, all-or-nothing).

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "CraftProcessor.h"
#include "CraftAssembleProcessor.generated.h"

/**
 * UCraftAssembleProcessor
 * 职责: 普通合成处理器: 校验材料齐全 -> 扣材料 -> 产出成品; 任一步失败则整体回滚(材料与产出都还原)。
 * 生命周期: 无状态 UObject, 由调用方(组件/测试)创建并持有; 不 Tick, 不持有容器与资产引用。
 * 数据来源: FCraftRecipe + 目标容器 IItemContainer; 不访问世界状态。
 * 修改注意: 事务性依赖 IItemContainer 的数量语义; 不要在这里加 UI/音效/发包, 表现层订阅事件即可。
 */
UCLASS(BlueprintType)
class CRAFTGAMEPLAY_API UCraftAssembleProcessor : public UObject, public ICraftProcessor
{
	GENERATED_BODY()

public:
	// --- ICraftProcessor ---
	virtual bool CanProcess(const FCraftRecipe& Recipe, const IItemContainer& Container) const override;
	virtual bool Process(const FCraftRecipe& Recipe, IItemContainer& Container) override;
};
