// CraftGameplay - player-side interaction finder: tracks the nearest usable IInteractable and triggers it.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CraftInteractionComponent.generated.h"

class AActor;

/**
 * UCraftInteractionComponent
 * 职责: 交互发现与触发: 周期性在 InteractionRange 内寻找最近的可交互 Actor (IInteractable), 缓存目标与提示文本,
 *       由 TryInteract 调用目标的 Interact。
 * 生命周期: 挂在玩家角色上, 每 0.15s Tick 一次; 目标用弱指针缓存, 目标失效时自动清空。
 * 数据来源: 世界中的 IInteractable 实现者(如 ACraftGatherNode); 提示文本由目标提供, 本组件不拼文案。
 * 修改注意: 当前按 TActorIterator 线性扫描(原型够用); 后续换空间查询/碰撞通道时保持对外的四个方法不变。
 */
UCLASS(ClassGroup = (Craft), meta = (BlueprintSpawnableComponent))
class CRAFTGAMEPLAY_API UCraftInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCraftInteractionComponent();

	/** Max distance (cm) from owner to an interactable actor. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Interaction", meta = (ClampMin = "0"))
	float InteractionRange = 250.0f;

	/** Rescan candidates now (tick calls this automatically). */
	void RefreshCandidate();

	/** Currently selected target, may be null. */
	AActor* GetCurrentTarget() const { return CurrentTarget.Get(); }

	/** Prompt of the current target; empty when there is no target. */
	const FText& GetCurrentPrompt() const { return CurrentPrompt; }

	/** True when a target is currently selected. */
	bool HasTarget() const { return CurrentTarget.IsValid(); }

	/** Interact with the current target, if any. */
	bool TryInteract();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	TWeakObjectPtr<AActor> CurrentTarget;
	FText CurrentPrompt;

	void ClearTarget();
};
