// CraftEditor - one-shot commandlet that (re)generates the bootstrap data tables under /Game/Data.
// Run:  UnrealEditor-Cmd.exe <uproject> -run=CraftDataBootstrap -unattended -nopause

#pragma once

#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "CraftDataBootstrapCommandlet.generated.h"

/**
 * UCraftDataBootstrapCommandlet
 * 职责: 从代码里写死的起步数据生成 /Game/Data/DT_Item_Base 与 /Game/Data/DT_Recipe_Base (开发期工具)。
 * 生命周期: 编辑器命令行一次性执行 (-run=CraftDataBootstrap); 不进发布包。
 * 数据来源: 本文件内的 SeedItems / SeedRecipes 表; 权威数据后续迁到策划 CSV, 由编辑器导入。
 * 修改注意: 重复运行会覆盖同名资产(以 RowName 为主键); 只用于起步, 不要在这里堆大量内容。
 */
UCLASS()
class CRAFTEDITOR_API UCraftDataBootstrapCommandlet : public UCommandlet
{
	GENERATED_BODY()

public:
	UCraftDataBootstrapCommandlet();

	// UCommandlet
	virtual int32 Main(const FString& Params) override;
};
