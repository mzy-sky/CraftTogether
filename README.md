# CraftTogether

仓库：<https://github.com/mzy-sky/CraftTogether>（public，main 受规则集保护，提交须经 PR 并通过 `repo-guard`；漏洞报告与加固基线见 [SECURITY.md](SECURITY.md)，贡献流程见 [CONTRIBUTING.md](CONTRIBUTING.md)）

宋式简素白描风格的 3D low poly 中国风开放世界沙盒游戏（修仙 / 武侠 / 丹药 / 符咒），Unreal Engine 5.9 + C++（逻辑不使用蓝图），Blender + GIMP 3.2.8 + Inkscape 原创美术。

> 当前状态：M0 骨架阶段，仅包含可编译的空模块，尚未开工玩法。

## 环境（本机已确认）

| 工具 | 版本 | 路径 |
|---|---|---|
| Unreal Engine | 5.9.0 (CL 61469031) | `D:\UE5\UE_5.9` |
| Visual Studio | 2026 Community 18.10 / Build Tools 18.9（MSVC 14.51） | `D:\vs2026\mvs\cmunity`、`C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools` |
| Blender | 5.3 (Steam) | `D:\steam\steamapps\common\Blender\blender.exe` |
| GIMP | 3.2.8 | `D:\gimp\GIMP 3\bin\gimp-3.exe` |
| Inkscape | 1.4.3 | `D:\Inkscape\bin\inkscape.exe` |
| Git / Git LFS | 2.51.0 / 3.7.0 | `D:\git\Git\cmd\git.exe` |

派生数据缓存（DDC）已重定向到 `D:\UE5\DDC`（用户环境变量 `UE-LocalDataCachePath`）。

## 构建

```powershell
# 编译编辑器目标（首次会生成 Binaries / Intermediate）
& "D:\UE5\UE_5.9\Engine\Build\BatchFiles\Build.bat" CraftTogetherEditor Win64 Development "-Project=D:\DevFolder\UE5\Game\craft_together\CraftTogether.uproject" -WaitMutex
```

> 用 Epic 启动器打开前，请确保启动器已完全重启以继承新的 DDC 环境变量。

## 测试

```powershell
# 无界面运行 Craft.* 自动化测试（事件总线、确定性哈希等）
& "D:\UE5\UE_5.9\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "D:\DevFolder\UE5\Game\craft_together\CraftTogether.uproject" -ExecCmds="Automation RunTests Craft;Quit" -unattended -nopause -nullrhi -nosplash -stdout -FullStdOutLogOutput
```

## 数据表与原型试玩

```powershell
# 重新生成起步数据表（/Game/Data/DT_Item_Base、DT_Recipe_Base，可重复覆盖）
& "D:\UE5\UE_5.9\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "D:\DevFolder\UE5\Game\craft_together\CraftTogether.uproject" -run=CraftDataBootstrap -unattended -nopause -nullrhi -nosplash
```

PIE 原型（M1 竖切片）：默认 GameMode 已是 `ACraftGameMode`（Pawn = `ACraftPlayerCharacter`）。在任意地图里放一个或多个 `CraftGatherNode`（自带 1m 方块占位），按 Play：
W/A/S/D 移动，E 采集（250cm 内最近的目标），鼠标左右转视角（旧式键位为开发期占位，后续换 EnhancedInput 资产）。

## 目录约定

```
CraftTogether.uproject      项目文件（唯一模块 CraftTogether，M0 内按规划拆分）
Source/                     C++ 源码（模块 Build.cs / Target.cs / .h /.cpp）
Config/                     工程配置（DefaultEngine / DefaultGame / DefaultInput）
Content/                    引擎资产（模型、材质、数据表等，二进制走 Git LFS）
Art/                        （待建）原创美术源文件：Blender / GIMP / Inkscape 工程
docs/                       （待建）架构文档、风格规范、ADR、开发日志
```

## 规范摘要（详见后续 docs/）

- 逻辑全部用 C++，蓝图不作为逻辑载体；跨模块只经 `CraftCore` 的接口与事件通信。
- 命名：`SM_` / `SK_` / `T_` / `M_` / `MI_` / `DT_` / `DA_`；网格 `SM_<类别>_<名称>_<变体>_<尺寸>`。
- 视觉：宋式简素白描，留白 ≥ 60%，四角边框，细匀墨线（0.75 / 1 / 1.5 三档），4 基色 + 2 强调色（朱砂=危险/选中/告警/敌方，石青=任务/秘境/友方）。
- 字体三档：题字（书法变体，仅标题/地名）／信息（高可读宋体，数字等宽）／备注（同族 Light）。
- 注释：每个 `UCLASS` / `USTRUCT` / `UENUM` 顶部写明职责、生命周期、数据来源、修改注意。
