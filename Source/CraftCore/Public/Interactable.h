// CraftCore - interaction contract shared by every interactable object (resource nodes, furnaces, doors, NPCs).

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Interactable.generated.h"

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class UInteractable : public UInterface
{
	GENERATED_BODY()
};

/**
 * IInteractable
 * 职责: 交互契约: 交互者(玩家角色)只认识这个接口, 不认识任何具体 Actor 类型。
 * 生命周期: 由 Actor / 组件实现; 交互者每次查询时临时获取, 不长期持有(对象可能被销毁)。
 * 数据来源: 提示文本与可用性由实现方根据自身状态计算(如资源是否耗尽)。
 * 修改注意: 保持三个方法即可; 需要更多交互数据(耗时、类型图标)时优先返回结构化结构体而不是增加虚函数数量。
 */
class CRAFTCORE_API IInteractable
{
	GENERATED_BODY()

public:
	/** Short prompt shown to the player, e.g. "Gather 枯枝". Must be cheap and side-effect free. */
	virtual FText GetInteractionPrompt(const AActor* Interactor) const = 0;

	/** Whether Interact() would currently succeed. Must be cheap and side-effect free. */
	virtual bool CanInteract(const AActor* Interactor) const = 0;

	/**
	 * Perform the interaction.
	 * @param Interactor the actor that triggered the interaction (may be null in tools/tests)
	 * @return true when the interaction was performed
	 */
	virtual bool Interact(AActor* Interactor) = 0;
};
