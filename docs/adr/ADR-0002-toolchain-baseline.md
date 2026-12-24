# ADR-0002 工具链与环境基线

- 状态：Accepted（含遗留项）
- 日期：2026-12-25

## 背景

UE 5.9.0（CL 61469031，安装于 `D:\UE5\UE_5.9`）明确禁用 MSVC 14.51.*（`Engine/Config/Windows/Windows_SDK.json`：优化器误编译导致内存损坏）。本机初始只有 VS 2026 自带的 MSVC 14.51，首次编译被 UBT 拒绝。

## 决策

- 引擎：UE 5.9.0，项目路径 `D:\DevFolder\UE5\Game\craft_together`，启动器验证通过后再升级引擎小版本。
- 编译：使用 VS 2026（18.13）自带的 **MSVC 14.52.37025**。它不在 UE 的禁用名单中（禁用：14.51.*、14.50.0–14.50.35722、14.44.0–14.44.35210 等），UBT 仅给出一条 caution 警告：“newer than latest preferred version 14.50.35717, please use caution”。
- DDC：通过用户环境变量 `UE-LocalDataCachePath=D:\UE5\DDC` 重定向到 D 盘（UE 5.9 安装版本地 DDC 走 Zen，`ZenServerInterface.cpp` 读取该变量覆盖 `Zen.AutoLaunch.DataPath`）。

## 遗留与跟进

- [ ] 若要消除 14.52 的 caution 警告：在 VS Installer“单个组件”补装 `MSVC v145 - VS 2026 C++ x64/x86 生成工具 (v14.50)`（组件 ID `Microsoft.VisualStudio.Component.VC.14.50.18.0.x86.x64`），装完校验 `cl.exe` 签名后重试。
- [x] 首次打开编辑器时确认 DDC 实际落到 `D:\UE5\DDC`——已于 2026-12-25 04:15 用 `UnrealEditor-Cmd.exe`（`-nullrhi` 跑自动化测试、带 `UE-LocalDataCachePath=D:/UE5/DDC`）验证：`D:\UE5\DDC\Zen\...` 生成 19 个文件，C 盘 `UnrealEngine\Common\Zen\Data` 无新写入。
- [ ] 当前已多装了 v14.50 的 ATL/MFC/CLI 支撑组件（无编译器本体），无害，可保留。

## 工具版本基线

| 工具 | 版本 | 路径 |
|---|---|---|
| UE | 5.9.0 | `D:\UE5\UE_5.9` |
| VS | 2026 Community 18.13.12514.329 | `D:\vs2026\mvs\cmunity` |
| MSVC | 14.52.37025（在用）/ 14.51.36231（禁用） | `VC\Tools\MSVC\` |
| Windows SDK | 10.0.26100.0 | — |
| Blender | 5.3（Steam） | `D:\steam\steamapps\common\Blender\blender.exe` |
| GIMP | 3.2.8 | `D:\gimp\GIMP 3\bin\gimp-3.exe` |
| Inkscape | 1.4.3 | `D:\Inkscape\bin\inkscape.exe` |
| Git / LFS | 2.51.0 / 3.7.0 | `D:\git\Git\cmd\git.exe` |
