# Security Policy

## 支持的版本

项目处于早期（0.0.x 预发布）。只有 `main` 分支的最新提交接受安全修复，旧提交与分支不单独维护。

## 报告漏洞

- **不要**在公开 Issue / PR / 讨论区披露未修复漏洞。
- 请使用 GitHub 私密漏洞报告：本仓库 **Security 标签页 → Report a vulnerability**（Private vulnerability reporting 已开启）。只有仓库维护者可见。
- 报告请包含：受影响的文件或功能、复现步骤、影响面、建议修复（如有）。若涉及密钥泄露，请只描述泄露位置与类型，不要粘贴密钥原文。
- 目标响应时间：3 个工作日内确认收到；修复后按需发布公告。

## 范围

- C++ 模块（`Source/`）、配置与数据（`Config/`、`Content/` 数据表）、CI 与仓库自动化（`.github/`、`tools/`）。
- 第三方依赖与工具链（Unreal Engine、Blender、GIMP、Inkscape）本身的漏洞请上报给对应厂商。

## 仓库加固基线（维护者）

| 项 | 状态 |
|---|---|
| Secret scanning + Push protection | 开启（GitHub 自动拦截密钥推送） |
| `main` 分支保护规则集（Ruleset） | 禁止删除、禁止强推、要求线性历史、必须经 PR 合入 |
| Actions 权限 | 不引用任何外部 Action（工作流仅用 git / python3 内建命令）；默认令牌只读；外部 fork PR 工作流需批准 |
| Fork PR 工作流审批 | 所有外部贡献者需批准后运行 |
| Dependabot | 警报开启；`github-actions` 依赖每周检查 |
| 私密漏洞报告 | 开启 |

## 提交者守则

- 密钥、令牌、私钥、`.env` 一律不入库；CI（`repo-guard`）会对常见密钥模式做静态拦截。
- 二进制资产走 Git LFS（见 `.gitattributes`），源文件必须入库。
- 直接向 `main` 的推送会被规则集拒绝；请使用分支 + Pull Request，并通过 `repo-guard` 检查。
