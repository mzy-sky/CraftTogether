// CraftEditor - one-shot commandlet that (re)generates the M1 test level /Game/Maps/L_TestScene.
// Run:  UnrealEditor-Cmd.exe <uproject> -run=CraftTestMap -unattended -nopause -nullrhi

#pragma once

#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "CraftTestMapCommandlet.generated.h"

/**
 * UCraftTestMapCommandlet
 * 职责: 从固定布局表生成 /Game/Maps/L_TestScene: 地面、全动态光照、PlayerStart、5 个采集节点、
 *       以及营地 / 树木 / 建筑样例等陈设, 供 PIE 验证「走近 → 提示 → 采集 → 背包」闭环。
 * 生命周期: 编辑器命令行一次性执行 (-run=CraftTestMap); 不进发布包。
 * 数据来源: 本文件内的固定布局表; 网格引用 /Game/Art/... (占位资产), Fab 资源到位后改为 /Game/ThirdParty/...
 * 修改注意: 重复运行会覆盖同名地图; 这里只摆场景, 不写玩法逻辑; 改布局只改本文件的静态表。
 */
UCLASS()
class CRAFTEDITOR_API UCraftTestMapCommandlet : public UCommandlet
{
	GENERATED_BODY()

public:
	UCraftTestMapCommandlet();

	// UCommandlet
	virtual int32 Main(const FString& Params) override;
};
