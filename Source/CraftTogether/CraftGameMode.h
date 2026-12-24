// CraftTogether - composition root: game mode wiring the default pawn (player character lives in CraftGameplay).

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CraftGameMode.generated.h"

/**
 * ACraftGameMode
 * 职责: M1 原型 GameMode: 把默认 Pawn 设为 ACraftPlayerCharacter; 不包含玩法逻辑。
 * 生命周期: 由引擎按 DefaultEngine.ini 的 GlobalDefaultGameMode 创建, 随地图世界销毁。
 * 数据来源: 无状态; 后续在这里装配 Subsystem/UI 等组合根内容。
 * 修改注意: 只做装配(谁是谁), 不要往 GameMode 里写采集/合成规则。
 */
UCLASS()
class CRAFTTOGETHER_API ACraftGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ACraftGameMode();
};
