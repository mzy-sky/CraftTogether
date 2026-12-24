# 3D 资产清单（首批，M1）

> 全部为原创低模（flat shading、原点在地面中心、1 单位 = 1 m）。源文件在 `Art/Source/Blender/<类别>/*.blend`，导出在 `Art/Export/<类别>/*.fbx`。

## 物品 / 采集物 (Items)

| 资产 | 三角面 | 顶点 | 材质槽 |
|---|---|---|---|
| `SM_BranchPile_01` | 120 | 70 | M_Craft_Bark |
| `SM_Stone_01` | 80 | 42 | M_Craft_Rock |
| `SM_Ore_Iron_01` | 120 | 72 | M_Craft_Rock,M_Craft_OreVein |
| `SM_Herb_Spirit_01` | 42 | 56 | M_Craft_Herb |
| `SM_Plank_01` | 36 | 24 | M_Craft_Wood |

## 自然环境 (Environment)

| 资产 | 三角面 | 顶点 | 材质槽 |
|---|---|---|---|
| `SM_Bamboo_Cluster_01` | 220 | 150 | M_Craft_Bamboo |
| `SM_Bush_01` | 60 | 36 | M_Craft_Leaf |
| `SM_Grass_Tuft_01` | 36 | 54 | M_Craft_Grass |
| `SM_Log_01` | 68 | 40 | M_Craft_Bark |
| `SM_Mushroom_01` | 156 | 90 | M_Craft_Paper,M_Craft_Rust |
| `SM_Rock_Boulder_01` | 80 | 42 | M_Craft_Rock |
| `SM_Rock_Flat_01` | 80 | 42 | M_Craft_Rock |
| `SM_Stump_01` | 64 | 36 | M_Craft_Bark,M_Craft_Wood |
| `SM_Tree_Broadleaf_01` | 104 | 62 | M_Craft_Bark,M_Craft_Leaf |
| `SM_Tree_Pine_01` | 66 | 41 | M_Craft_Bark,M_Craft_Pine |

## 建筑模块 (1-2m 网格) (Building)

| 资产 | 三角面 | 顶点 | 材质槽 |
|---|---|---|---|
| `SM_Chest_01` | 60 | 40 | M_Craft_Wood,M_Craft_Iron |
| `SM_Fence_01` | 60 | 40 | M_Craft_Wood |
| `SM_Floor_Tile_01` | 12 | 8 | M_Craft_Paving |
| `SM_Pillar_Wood_01` | 36 | 24 | M_Craft_Wood,M_Craft_Paving |
| `SM_Roof_Ridge_01` | 36 | 24 | M_Craft_RoofTile |
| `SM_Roof_Tile_01` | 72 | 48 | M_Craft_RoofTile |
| `SM_Stove_Furnace_01` | 100 | 58 | M_Craft_Rock,M_Craft_Iron,M_Craft_Ink |
| `SM_Wall_Plain_01` | 36 | 24 | M_Craft_Plaster,M_Craft_Wood |
| `SM_Wall_Window_01` | 108 | 72 | M_Craft_Plaster,M_Craft_Wood |
| `SM_Workbench_01` | 72 | 48 | M_Craft_Wood,M_Craft_Bark |

## 道具与工具 (Props)

| 资产 | 三角面 | 顶点 | 材质槽 |
|---|---|---|---|
| `SM_Campfire_01` | 192 | 114 | M_Craft_Rock,M_Craft_Bark |
| `SM_Charm_Talisman_01` | 36 | 24 | M_Craft_Paper,M_Craft_Wood,M_Craft_Cinnabar |
| `SM_Pill_Bottle_01` | 112 | 64 | M_Craft_Porcelain,M_Craft_Cinnabar,M_Craft_Wood |
| `SM_Stone_Lantern_01` | 60 | 40 | M_Craft_Rock,M_Craft_Paper |
| `SM_Tool_Axe_01` | 48 | 30 | M_Craft_Bark,M_Craft_Rock |
| `SM_Tool_Pickaxe_01` | 52 | 34 | M_Craft_Bark,M_Craft_Rock |

合计 **31** 个 3D 资产（Items 5、Building 10、Environment 10、Props 6）。

## 2D 原型

- 色板表 `Art/Export/UI/craft_palette.png`（12 色：4 基底 + 2 强调 + 6 材质色）
- 纸纹 `Art/Export/UI/T_UI_Paper_Grain.png`（512 灰度噪声）
- 物品图标 `Art/Export/Icons/icon_item_{branch,stone,ore,herb,plank}.png`（256，白描线性）

## 导入去向 (`-run=CraftArtImport`)

- `/Game/Art/Items`、`/Game/Art/Environment`、`/Game/Art/Building`、`/Game/Art/Props`：静态网格 + 自动生成基础材质 `M_Craft_*`
- `/Game/Art/Icons`：物品图标贴图；`/Game/Art/UI`：色板与纸纹贴图

## 已知偏差（后续处理）

- 部分资产用 2-3 个材质槽（如 `SM_Ore_Iron_01`、`SM_Wall_Window_01`、`SM_Stove_Furnace_01`），与单材质槽规范有偏离；待色板主材质 + 顶点色方案落地后合并。
- 材质目前是 FBX 导入自动生成的基础材质，不是 Toon / 色板主材质。
