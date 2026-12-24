// CraftGameplay - minimal third-person player character for the M1 vertical slice.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CraftPlayerCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UCraftInteractionComponent;
class UCraftInventoryComponent;

/**
 * ACraftPlayerCharacter
 * 职责: 最小可玩角色: 移动/视角 + 背包组件 + 交互组件; 按 E 触发当前交互目标。
 * 生命周期: 由 ACraftGameMode 作为 DefaultPawnClass 生成; 不持有任何界面与存档状态。
 * 数据来源: 输入来自旧式键位绑定(开发期占位, 后续替换为 EnhancedInput 资产); 背包/交互状态在各自组件里。
 * 修改注意: 输入绑定只做原型, 不要在角色里写玩法规则(采集/合成应在目标或子系统里)。
 */
UCLASS()
class CRAFTGAMEPLAY_API ACraftPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ACraftPlayerCharacter();

	UPROPERTY(VisibleAnywhere, Category = "Craft|Player")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, Category = "Craft|Player")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, Category = "Craft|Player")
	TObjectPtr<UCraftInventoryComponent> Inventory;

	UPROPERTY(VisibleAnywhere, Category = "Craft|Player")
	TObjectPtr<UCraftInteractionComponent> Interaction;

protected:
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
	void MoveForward(float Value);
	void MoveBackward(float Value);
	void MoveRight(float Value);
	void MoveLeft(float Value);
	void Turn(float Value);
	void LookUp(float Value);
	void OnInteractPressed();
};
