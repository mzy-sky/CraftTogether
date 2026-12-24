# 贡献指南

1. **不直接推 main**：从 `main` 切分支 `feat/<主题>`、`fix/<主题>`、`docs/<主题>`，通过 Pull Request 合入（规则集要求 PR + 线性历史，0 个批准即可自合并）。
2. **提交信息**：`<type>(<scope>): <summary>`，type ∈ `feat / fix / docs / chore / refactor / test`，例：`feat(core): add UInteractable contract`。
3. **必须通过 `repo-guard`**（`.github/workflows/repo-guard.yml`）：模块边界（ADR-0001）与密钥模式静态检查；本地可运行 `python3 tools/ci/check_repo.py`。
4. **架构变更先写 ADR**（`docs/adr/`），再改代码；重构不得破坏模块依赖方向。
5. **注释纪律**：新增 `UCLASS / USTRUCT / UENUM` 顶部必须写清职责、生命周期、数据来源、修改注意。
6. **不要提交**：密钥 / 令牌 / 私钥 / `.env`；未走 LFS 的二进制；`Binaries/`、`Intermediate/`、`Saved/`、`DerivedDataCache/`。
7. **美术资产**：源文件（.blend / .xcf / .svg）与导出物一起提交（LFS），命名遵循 `docs/art/asset-pipeline.md`。
