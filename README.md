# CraftTogether

仓库：<https://github.com/mzy-sky/CraftTogether>（public，main 受规则集保护，提交须经 PR 并通过 `repo-guard`；漏洞报告与加固基线见 [SECURITY.md](SECURITY.md)，贡献流程见 [CONTRIBUTING.md](CONTRIBUTING.md)）

宋式简素白描风格的 3D low poly 中国风开放世界沙盒游戏（修仙 / 武侠 / 丹药 / 符咒），Unreal Engine 5.9 + C++（逻辑不使用蓝图），Blender + GIMP 3.2.8 + Inkscape 原创美术。

> 当前状态：M1 竖切片阶段 —— 事件总线 / 背包 / 普通合成 / 采集节点 / 测试场景已落地，自动化测试可跑。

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

PIE 原型（M1 竖切片）：默认 GameMode 已是 `ACraftGameMode`（Pawn = `ACraftPlayerCharacter`）。默认地图 `/Game/Maps/L_TestScene` 里已摆好采集节点，按 Play：
W/A/S/D 移动，E 采集（250cm 内最近的目标），鼠标左右转视角（旧式键位为开发期占位，后续换 EnhancedInput 资产）。

## 测试场景（L_TestScene）

```powershell
# 重新生成测试场景 /Game/Maps/L_TestScene（可重复覆盖）
& "D:\UE5\UE_5.9\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "D:\DevFolder\UE5\Game\craft_together\CraftTogether.uproject" -run=CraftTestMap -unattended -nopause -nullrhi -nosplash
```

- `GameDefaultMap` / `EditorStartupMap` 均指向 `L_TestScene`。
- 内容：40m×40m 地面（顶面 Z=0）、全动态日光 + 天空 + 天光（实时捕获）+ 高度雾、`PlayerStart`（原点）、
  **6 个采集节点**（树枝 / 石块 / 铁矿石 / 灵草 / 木板 + 额外树枝点，各带 `SM_` 网格）、
  营地（篝火 / 工坊 / 木箱 / 炉灶 / 石灯 / 工具 / 符纸 / 丹瓶）、围栏、石板小径、建筑样例（白墙 / 窗墙 / 木柱）、
  树木竹林、岩石灌木、树桩倒木蘑菇等 43 件陈设。
- 采集节点网格当前引用 `/Game/Art/Items/SM_*`（自建占位）；Fab 免费资源到位后替换为 `/Game/ThirdParty/...`，布局不变。

## 目录约定

```
CraftTogether.uproject      项目文件（组合根模块）
Source/                     C++ 源码（CraftTogether 组合根 + CraftCore/World/Gameplay/UI/Editor/Tests）
Config/                     工程配置（DefaultEngine / DefaultGame / DefaultInput / DefaultGameplayTags）
Content/                    引擎资产；第三方 Fab 资产放 Content/ThirdParty/（不入库，见 docs/art/third-party-assets.md）
Art/                        自建美术源文件与导出（Blender / Inkscape）
docs/                       架构文档、风格规范、ADR、开发日志
```

## 规范摘要（详见后续 docs/）

- 逻辑全部用 C++，蓝图不作为逻辑载体；跨模块只经 `CraftCore` 的接口与事件通信。
- 命名：`SM_` / `SK_` / `T_` / `M_` / `MI_` / `DT_` / `DA_`；网格 `SM_<类别>_<名称>_<变体>_<尺寸>`。
- 视觉：宋式简素白描，留白 ≥ 60%，四角边框，细匀墨线（0.75 / 1 / 1.5 三档），4 基色 + 2 强调色（朱砂=危险/选中/告警/敌方，石青=任务/秘境/友方）。
- 字体三档：题字（书法变体，仅标题/地名）／信息（高可读宋体，数字等宽）／备注（同族 Light）。
- 注释：每个 `UCLASS` / `USTRUCT` / `UENUM` 顶部写明职责、生命周期、数据来源、修改注意。
