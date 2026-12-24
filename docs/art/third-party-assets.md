# 第三方美术资源接入规范

> 状态：v0.1（2026-12-25）｜替代原「全部 3D 资产自行制作」的方向
> 相关：`docs/art/style-guide.md`、`docs/art/asset-pipeline.md`、`docs/adr/ADR-0001-module-boundaries.md`

## 1. 为什么改方向

原计划全部 3D 资产用 Blender 原创。实际执行后，策略调整为：**几何与贴图使用 Fab（原虚幻商城）的免费可商用资源，风格的"外壳"（色板、光照、线条、后处理）仍由项目自己控制。**

理由：

- 免费商用包能一次性提供成套的中国古建/自然环境几何，数量与完成度远高于单人程序化建模；
- 真正决定"宋式简素白描"观感的不是几何本身，而是色板、明暗阶数、描边与留白，这些必须自己做；
- 自建的低模资产（`Art/`、`Content/Art/`）保留为备选与原型占位，不再扩展。

## 2. 许可合规（必须遵守）

Fab 上的免费资源绝大多数采用 **Fab Standard License（标准许可）**：

| 允许 | 不允许 |
|---|---|
| 在商业与非商业项目中使用 | **再分发资产本身**（含上传到公开仓库、转卖、打包成资产库） |
| 修改、二次创作 | 把资产用在竞争对手的素材市场 |
| 在游戏成品中随游戏发布 | 声称资产是自己原创 |

**由此得到的仓库规则：**

1. 第三方资产一律放在 `Content/ThirdParty/<发布者>_<包名>/`，该目录 **不进入 Git**（见 `.gitignore`）。
2. 仓库中只保留本清单（名称、链接、许可、领取日期、本地路径、用途），不保留任何资产字节。
3. 每个包在领取时确认一次许可类型；若为 `Creative Commons`（CC0/CC-BY）可单独备注，CC0 才允许入库。
4. 换机/新成员：按本清单重新领取即可恢复，不依赖仓库。

## 3. 已确认的候选包（Fab，免费）

以下均为 2026-12-25 在 fab.com 免费筛选下核实存在的条目。

| 名称 | 发布者 | 链接 | 格式 | 规模 | 风格 | 用途 | 状态 |
|---|---|---|---|---|---|---|---|
| **Imperial China Village – Free Sample** | npcslayer0928 | https://www.fab.com/listings/c6350a5b-d52a-4b07-8625-f230b8ce807c | FBX / glTF / OBJ（另含 Unity 包） | 46 个模型，含白墙、马头墙、瓦坡、红灯笼、拱桥、乌篷船、柳树、桃树、太湖石、茶楼、药铺、市集摊、石井、石板地、运河 | 风格化中国江南水乡（4K 图集，16 个带 LOD） | **主力**：建筑 + 环境 + 道具 | 待领取 |
| Free Stylized Chinese Windows Set | LapaModels | https://www.fab.com/listings/ee453f04-862b-4412-9d52-5961fdbab2c6 | FBX | 一组中式窗 | 风格化 | 建筑细部补充 | 待领取 |
| Asian Lanterns – Free Low Poly | MXRblend | https://www.fab.com/listings/ee03e56d-99e8-4fdb-893d-3396e76f6627 | FBX | 3 盏灯笼 | 低模 | 灯笼补充 | 待领取 |
| Low Poly Chinese Town – Free Sample | EH98 | https://www.fab.com/listings/612561fe-95c6-46e0-94de-e8c0ebbc3aa1 | FBX | 5 个模型 | 低模 | 低模风格备选 | 待领取 |
| Stylized Eastern Village | AleksandrIvanov | https://www.fab.com/listings/9841fee2-683f-4e68-adb8-bafec270a251 | UE | 小套 | 风格化东方村庄 | 备选 | 待领取 |

**不推荐**（评估后排除）：

- `KHS - ...` 韩国遗产厅系列：数量大、质量高，但为写实扫描，风格与"简素白描"差距最大；
- Quixel Megascans / 写实材质包：PBR 写实，与低饱和平涂方向冲突；
- 各类"中式单件扫描"（石柱、花瓶、发簪）：零散、写实、无法成场景。

## 4. 风格一致策略（关键）

**不同免费包之间不可能天生一致**——它们的色温、饱和度、明暗阶数、描边策略都不同。一致只能靠统一"外壳"：

1. **统一色板**：所有第三方材质都替换为项目色板（`style-guide.md` 的 4 基色 + 2 强调色），极端饱和度压到规定范围内；
2. **统一明暗阶数**：Toon 阶梯光照 2–3 阶 + 边缘光，不用写实 PBR 高光；
3. **统一线条**：世界内三渲二描边 0.75 / 1 / 1.5 三档细墨线，与 HUD 同档；
4. **统一后处理**：纸纹叠加、轻微宣纸底、低饱和 LUT；
5. **不追求包内自带的材质表现**：导入后关闭其原始材质，用项目的 `M_Craft_StyleMaster` 重新着色。

> 结果：几何 100% 来自商城，观感 100% 由项目控制。这也是"风格一致"唯一可实现的路径。

## 5. 本地目录约定

```
ThirdPartyDownloads/                          ← 用户下载的原始 zip / fbx / gltf（git 忽略）
Content/ThirdParty/<发布者>_<包名>/           ← 导入后的 uasset（git 忽略）
  Meshes/
  Materials/
  Textures/
```

- `Content/ThirdParty/` 不进版本库；`Content/Art/`（自建资产）保持现状，作为原型占位。
- 导入后需在 `docs/art/third-party-assets.md` 的登记表中补充：领取日期、实际路径、已使用的资产清单。

## 6. 获取步骤（需要人工完成）

1. 打开 https://www.fab.com 并登录 Epic 账号；
2. 逐个打开上表链接，点击 **领取 / Add to library**（免费，不扣款）；
3. 打开 Fab 的 Library 页面，下载对应 zip 包；
4. 放到 `D:\DevFolder\UE5\Game\craft_together\ThirdPartyDownloads\`（目录已存在，不进 Git）；
5. 告知后由 `-run=CraftThirdPartyImport` 导入（命令脚本随资源到位后补）。

## 7. 登记表（领取后填写）

| 包名 | 领取日期 | 原始文件 | 导入路径 | 备注 |
|---|---|---|---|---|
| | | | | |
