// CraftEditor - one-shot commandlet that imports the exported art batch (FBX meshes, PNG textures) into /Game/Art.
// Run:  UnrealEditor-Cmd.exe <uproject> -run=CraftArtImport -unattended -nopause

#pragma once

#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "CraftArtImportCommandlet.generated.h"

/**
 * UCraftArtImportCommandlet
 * 职责: 把 Art/Export 下的 FBX / PNG 批量导入为项目资产 (StaticMesh / Texture2D), 目标目录 /Game/Art/*。
 * 生命周期: 编辑器命令行一次性执行 (-run=CraftArtImport); 不进发布包。
 * 数据来源: Art/Export/Items/*.fbx、Art/Export/Icons/*.png、Art/Export/UI/*.png。
 * 修改注意: 重复运行会替换同名资产; 导入后的资产在编辑器里可再调整(如材质替换), 不要把手工调整写回本脚本。
 */
UCLASS()
class CRAFTEDITOR_API UCraftArtImportCommandlet : public UCommandlet
{
	GENERATED_BODY()

public:
	UCraftArtImportCommandlet();

	// UCommandlet
	virtual int32 Main(const FString& Params) override;
};
