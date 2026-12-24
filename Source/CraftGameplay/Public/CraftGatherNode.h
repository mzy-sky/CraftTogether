// CraftGameplay - a gatherable resource node (branch pile, ore vein, herb cluster ...).

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable.h"
#include "CraftGatherNode.generated.h"

class USceneComponent;
class UStaticMeshComponent;

/**
 * ACraftGatherNode
 * 职责: 最小可交互采集节点: 实现 IInteractable, 每次交互把资源放进交互者的 UCraftInventoryComponent,
 *       扣减剩余次数, 并通过事件总线广播 Craft.Resource.Gathered 与 Craft.Interaction.Performed。
 * 生命周期: 场景 Actor, 无 Tick; RemainingCharges 耗尽后隐藏网格; 状态保存在自身(唯一所有者)。
 * 数据来源: ResourceItemId / YieldPerGather / RemainingCharges 为编辑期配置; 运行时只读并消耗。
 * 修改注意: 不要在 Interact 里直接改容器内部数组, 只用 IItemContainer 接口; 资源再生(按节气恢复)属于后续世界域, 不要塞进节点。
 */
UCLASS()
class CRAFTGAMEPLAY_API ACraftGatherNode : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	ACraftGatherNode();

	/** Item definition id granted per gather (row name in the item definition table). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Gather")
	FName ResourceItemId = FName("Item.Raw.Branch");

	/** How many items one gather hands over (clamped to RemainingCharges). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Gather", meta = (ClampMin = "1"))
	int32 YieldPerGather = 1;

	/** Gathers left before the node is depleted. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Gather", meta = (ClampMin = "0"))
	int32 RemainingCharges = 3;

	/** Name shown in the interaction prompt. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft|Gather")
	FText DisplayName;

	// --- IInteractable ---
	virtual FText GetInteractionPrompt(const AActor* Interactor) const override;
	virtual bool CanInteract(const AActor* Interactor) const override;
	virtual bool Interact(AActor* Interactor) override;

	/** True once RemainingCharges reaches zero. */
	bool IsDepleted() const { return RemainingCharges <= 0; }

private:
	UPROPERTY(VisibleAnywhere, Category = "Craft|Gather")
	TObjectPtr<UStaticMeshComponent> MeshComponent;
};
