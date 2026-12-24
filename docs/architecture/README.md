# 架构总览

> 状态：M0 骨架。模块边界与目录已落地（见 `Source/`），接口与数据类型在 M1 逐个填入。

## 1. 模块分层

| 模块 | 类型 | 职责 | 允许依赖 |
|---|---|---|---|
| **CraftTogether** | Runtime（primary / 组合根） | 启动流程、GameMode/GameInstance 等编排；唯一可同时看到世界、玩法、UI 的模块 | 全部运行时模块 |
| **CraftCore** | Runtime | 共享类型、玩法接口、事件总线契约（GameplayTag）、存档契约、数据注册表、日志分类 | 仅引擎基础：Core / CoreUObject / Engine / GameplayTags |
| **CraftWorld** | Runtime | 世界生成 L0–L3、区块流式与差分、生态、灵气场、节气时钟 | CraftCore |
| **CraftGameplay** | Runtime | 物品与容器、制造五处理器（合成 / 冶炼 / 炼丹 / 制符 / 改装）、建造、角色、战斗与 AI | CraftCore |
| **CraftUI** | Runtime | HUD 三态状态机、菜单、ViewModel | CraftCore + UMG / Slate |
| **CraftEditor** | Editor | 资产命名与面数校验、数据表完整性检查、Blender 导入辅助 | CraftCore + UnrealEd |
| **CraftTests** | DeveloperTool | 自动化测试（生成确定性合约、配方求值、存档往返） | CraftCore / World / Gameplay |

依赖方向图（只允许从上往下）：

```
CraftTogether（组合根）
  ├─ CraftWorld ─────┐
  ├─ CraftGameplay ──┼──→ CraftCore
  └─ CraftUI ────────┘
CraftEditor ──→ CraftCore (+ UnrealEd)
CraftTests  ──→ CraftCore / CraftWorld / CraftGameplay
```

## 2. 硬规则（可检查）

- **R1 依赖单向**：CraftWorld / CraftGameplay / CraftUI 互相**不得**在 `Build.cs` 里声明依赖，也**不得** `#include` 对方头文件。唯一允许横向引用的是 CraftTogether 组合根。
- **R2 通信三选一**：同步查询走接口；异步广播走事件总线（GameplayTag + 弱类型载荷）；高频状态走只读快照。禁止 Actor 之间互相 `Find`/`Get` 取对方。
- **R3 状态唯一所有者**：见 §4。非所有者只能读快照或发意图，不得持有第二份可写副本。
- **R4 组合优于继承**：能力用组件拼装（`UInventoryComponent` / `UCraftStationComponent` / `UInteractableComponent`），Role 类只做编排。
- **R5 数据三层**：Definition（只读定义，含 ID）→ State（运行时，引用 DefID）→ Save（只存差分，带 SchemaVersion）。
- **R6 逻辑只在 C++**：蓝图不作为逻辑载体。
- **R7 变更留痕**：接口、数据格式、架构边界的改动先写 ADR，再改代码。

## 3. 接口边界（在 CraftCore 中规划，M1 落地）

| 接口 / Subsystem | 职责 | 备注 |
|---|---|---|
| `UInteractable` | 交互提示 + 执行交互 | 采集节点、矿脉、丹炉、门、NPC 共用 |
| `UItemContainer` | 增删查物品 + 变更广播 | 背包、箱子、丹炉输入槽统一实现 |
| `UCraftProcessor` | `CanProcess / Evaluate / Commit` | 合成、冶炼、炼丹、制符、改装各一个实现 |
| `IChunkGenerator` / `IRegionProvider` | 世界生成对外供应面 | 只暴露给 CraftWorld 与快照投影 |
| `USaveable` | 版本化读写 | 按拥有者注册，存档不感知具体类 |
| `UCraftEventBus` | GameplayTag + 载荷的全局事件 | 跨模块唯一的异步通道 |
| `UCraftDataRegistry` | DefID → Definition 查表 | 主键唯一性由 CraftEditor 校验 |

## 4. 状态所有权表（草案，M1 按实现补全）

| 状态 | 唯一所有者 | 其他模块可做 |
|---|---|---|
| 角色位置 / 属性 / 灵力 | CraftGameplay（角色组件） | 只读 |
| 背包与容器内容 | CraftGameplay（物品域） | 经 `UItemContainer` 查询 / 收事件 |
| 制造进度与配方求值 | CraftGameplay（制造域） | 发意图 + 收事件 |
| 区块地形、改动差分 | CraftWorld | 只读快照 |
| 世界时间 / 节气 / 灵气场 | CraftWorld | 只读 |
| 任务 / 成就进度 | CraftCore（事件域，待定） | 发事件 |
| HUD 显示状态（三态） | CraftUI | 玩法只发 `UI.HUD.State.*` Tag |

## 5. 目录约定

```
Source/
  CraftCore/      Public/  Private/  CraftCore.Build.cs
  CraftWorld/     ...
  CraftGameplay/  ...
  CraftUI/        ...
  CraftEditor/    ...
  CraftTests/     ...
  CraftTogether/  组合根模块（CraftTogether.h/.cpp、Build.cs）
  CraftTogether.Target.cs / CraftTogetherEditor.Target.cs
```

每个模块自带一个日志分类：`LogCraftCore / LogCraftWorld / LogCraftGameplay / LogCraftUI / LogCraftEditor / LogCraftTests`，日志必须走分类，禁止裸 `UE_LOG`。

## 6. 架构守卫（M1 起纳入检查）

- 扫描各模块 `Public/` `Private/` 中的 `#include` 与 `Build.cs` 依赖，出现跨层引用即失败。
- 新增 `GameplayTag` 需在 `Config/DefaultGameplayTags.ini` 登记，禁止散落字符串。
- 任何 `UCLASS` / `USTRUCT` / `UENUM` 缺四段式注释（职责 / 生命周期 / 数据来源 / 修改注意）即视为未完成。

参见：`docs/adr/ADR-0001-module-boundaries.md`

## 7. 已落地的契约（M1 起始）

| 文件 | 内容 | 验证 |
|---|---|---|
| `CraftCore/Public/Interactable.h` | `UInteractable` 三方法交互契约（GetInteractionPrompt / CanInteract / Interact） | 编译期契约 |
| `CraftCore/Public/CraftEvent.h`、`CraftEventBus.h` | `FCraftEvent` 弱类型载荷 + `UCraftEventBus`（WorldSubsystem；频道即 GameplayTag；订阅父标签可收子标签事件） | 自动化测试 `Craft.Core.EventBus` |
| `CraftWorld/Public/CraftDeterministic.h` | `FCraftDeterministic`：splitmix64 确定性哈希，黄金向量锁定算法 | 自动化测试 `Craft.World.Deterministic` |
| `CraftCore/Public/CraftItemTypes.h`、`ItemContainer.h` | `FCraftItemStack`（ItemId + Count）与 `IItemContainer`（CountItem / AddItem / RemoveItem / GetAllStacks / GetCapacity） | 编译期契约 |
| `CraftGameplay/Public/CraftItemDefinition.h` | `FCraftItemDefRow`：物品定义表行结构（DisplayName / MaxStack / Category），主键为 RowName | 编译期契约 |
| `CraftGameplay/Public/CraftInventoryComponent.h` | `UCraftInventoryComponent`：`IItemContainer` 参考实现（容量、堆叠合并/溢出、部分添加、变更广播 `Craft.Inventory.Changed`） | 自动化测试 `Craft.Gameplay.Inventory` |
| `CraftGameplay/Public/CraftGatherNode.h` | `ACraftGatherNode`：`IInteractable` 参考实现；交互 → 扣自身次数 → 往交互者背包塞物品 → 广播 `Craft.Resource.Gathered` / `Craft.Interaction.Performed` | 编译期契约（场景 Actor 待编辑器验证） |
| `CraftCore/Public/RecipeTypes.h` | `FCraftIngredient` / `FCraftRecipe`：输入清单 + 输出清单 + 基础耗时（纯值类型） | 编译期契约 |
| `CraftCore/Public/CraftProcessor.h` | `ICraftProcessor`：CanProcess / Process，Process 必须事务性（失败零副作用） | 编译期契约 |
| `CraftGameplay/Public/CraftRecipeDefinition.h` | `FCraftRecipeRow`：配方表行结构（RowName = RecipeId，`ToRecipe` 转值类型） | 自动化测试 `Craft.Gameplay.Assemble` |
| `CraftGameplay/Public/CraftAssembleProcessor.h` | `UCraftAssembleProcessor`：普通合成处理器（扣料 → 产出；放不下则回滚材料与已产出物） | 自动化测试 `Craft.Gameplay.Assemble` |
| `CraftGameplay/Public/CraftInteractionComponent.h` | `UCraftInteractionComponent`：0.15s 周期扫描范围内最近的 `IInteractable`，缓存目标与提示，`TryInteract()` 触发 | 编译期契约（场景行为待 PIE 验证） |
| `CraftGameplay/Public/CraftPlayerCharacter.h` | `ACraftPlayerCharacter`：最小可玩角色（弹簧臂相机 + 背包组件 + 交互组件 + WASD/E/鼠标原型键位） | 编译期契约（待 PIE 验证） |
| `CraftTogether/CraftGameMode.h` | `ACraftGameMode`：组合根 GameMode，把 DefaultPawn 指到 `ACraftPlayerCharacter`（`GlobalDefaultGameMode` 已配置） | 编译期契约 |
| `CraftEditor/Public/CraftDataBootstrapCommandlet.h` | `UCraftDataBootstrapCommandlet`：一次性命令脚本，生成 `/Game/Data/DT_Item_Base`（5 行）与 `/Game/Data/DT_Recipe_Base`（1 行） | 已运行：`-run=CraftDataBootstrap` 退出码 0 |
| `Content/Data/DT_Item_Base.uasset`、`DT_Recipe_Base.uasset` | 起步数据表资产（Git LFS 管理） | 由命令脚本生成并可重复覆盖 |

- 所有 GameplayTag 统一在 `Config/DefaultGameplayTags.ini` 登记（含 `Craft.*` 事件与 `UI.HUD.State.*` 频道）。
- 测试运行方式见 `README.md`「测试」一节；无界面跑法：`UnrealEditor-Cmd.exe <uproject> -ExecCmds="Automation RunTests Craft;Quit" -nullrhi -unattended`。
