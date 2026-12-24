# 资产制作与命名规范

> 全部 3D 资产由 Blender 原创；平面美术用 GIMP 3.2.8 + Inkscape，或 Blender 三渲二。源文件必须入库（Git LFS）。

## 1. 目录结构

```
Art/
  Source/
    Blender/<Category>/*.blend      必需，原始工程
    GIMP/*.xcf                      必需，位图原稿
    Inkscape/*.svg                  必需，矢量原稿
  Export/                           中间导出（FBX / PNG），供导入 UE
Content/                            引擎资产（.uasset / .umap，LFS）
```

- `Art/Source/**` 三件套（.blend / .xcf / .svg）缺失的资产视为未完成，不得进入 `Content/`。
- 导出物进 `Content/` 时保持插件式路径：`Content/Items/...`、`Content/World/...`、`Content/UI/...`。

## 2. Blender 约定

- 单位米、Z-up、-Y forward；导出 FBX 缩放 1，1m = 100 UU。
- 原点在底部中心；变换全部应用（无残留旋转、无非等比缩放）。
- 模块化尺寸只允许 0.5 / 1 / 2 / 3 m 四档；建筑以 1m 为模数，地块 2m。
- 连接件必须公母同尺寸，保证任意两段可拼。

## 3. 材质策略（合批的关键）

- 全项目共享一张 512 色板贴图 + 顶点色，辅以少量 Trim Sheet。
- 单资产单材质槽；材质实例只改 tint / 色板索引参数，不新增贴图。
- 三渲二材质走统一 Toon ShadingModel；所有描边宽度取 Style Guide 线宽档。

## 4. 命名

### 4.1 资产前缀

| 前缀 | 用途 | 示例 |
|---|---|---|
| `SM_` | 静态网格 | `SM_Rock_Taihu_02_1m` |
| `SK_` | 骨骼网格（角色 / 生物） | `SK_Deer_01` |
| `T_` | 贴图（`_D` 底色 / `_N` 法线 / `_M` 遮罩） | `T_Plant_Bamboo_D` |
| `M_` / `MI_` | 母材质 / 材质实例 | `MI_Stone_Taihu` |
| `P_` | 粒子 / 特效 | `P_Fire_Talisman` |
| `DT_` / `DA_` | 数据表 / 数据资产 | `DT_Item_Base` |
| `WBP_` | UMG Widget（仅皮肤用，逻辑在 C++） | `WBP_HUD_Root` |

禁止 `BP_` 逻辑资产进入项目（蓝图不作为逻辑载体）。

### 4.2 网格命名公式

`SM_<类别>_<名称>_<变体两位>_<尺寸>`

- 例：`SM_Rock_Taihu_02_1m`、`SM_Tree_Pine_01_3m`
- 变体两位编号（01 起）；尺寸后缀只为模块化资产保留。

## 5. 验收清单

- [ ] 命名与路径符合上面规则
- [ ] 面数不超预算（超标由 CraftEditor 校验报出）
- [ ] 单材质槽、无额外贴图
- [ ] 原点 / 变换干净、尺寸落在四档
- [ ] 源文件（.blend / .xcf / .svg）已提交
- [ ] 与 `docs/art/style-guide.md` 抽检项一致（色板、线宽、剪影）
