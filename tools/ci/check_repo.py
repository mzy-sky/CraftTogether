#!/usr/bin/env python3
"""repo-guard: static checks for the CraftTogether repository.

Checks performed (cheap, dependency-free, runs on ubuntu-latest or locally):
  1. Module declarations   - every module in CraftTogether.uproject has Source/<Name>/<Name>.Build.cs.
  2. Module boundaries     - ADR-0001: CraftCore / CraftWorld / CraftGameplay / CraftUI must not
                             depend on or include each other's headers.
  3. Secret hygiene        - no committed private keys / known token formats / .env-like files.

Usage:  python3 tools/ci/check_repo.py
Exit:   0 = pass, 1 = violations (details printed).
"""

from __future__ import annotations

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / "Source"

# ADR-0001: layers that may only depend on CraftCore (+ engine modules).
LAYER_MODULES = ("CraftWorld", "CraftGameplay", "CraftUI")
# Modules that must never depend on a layer module.
STRICT_MODULES = LAYER_MODULES + ("CraftCore",)

FAILS: list[str] = []


def fail(msg: str) -> None:
    FAILS.append(msg)


def strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    return re.sub(r"//.*", "", text)


def iter_source_files(base: Path, exts: set[str]):
    if not base.is_dir():
        return
    for path in base.rglob("*"):
        if path.is_file() and path.suffix.lower() in exts:
            yield path


def check_module_declarations() -> None:
    uproject = ROOT / "CraftTogether.uproject"
    if not uproject.is_file():
        fail("CraftTogether.uproject is missing")
        return
    try:
        data = json.loads(uproject.read_text(encoding="utf-8"))
    except Exception as exc:  # noqa: BLE001
        fail(f"CraftTogether.uproject is not valid JSON: {exc}")
        return
    for entry in data.get("Modules", []):
        name = entry.get("Name", "")
        if not name:
            fail("uproject contains a module entry without Name")
            continue
        if not (SOURCE / name).is_dir():
            fail(f"module '{name}' declared in uproject but Source/{name}/ is missing")
        if not (SOURCE / name / f"{name}.Build.cs").is_file():
            fail(f"missing Source/{name}/{name}.Build.cs")


def check_module_boundaries() -> None:
    for module in STRICT_MODULES:
        forbidden = [m for m in LAYER_MODULES if m != module]

        build_cs = SOURCE / module / f"{module}.Build.cs"
        if build_cs.is_file():
            text = strip_comments(build_cs.read_text(encoding="utf-8", errors="replace"))
            for other in forbidden:
                if f'"{other}' in text:
                    fail(
                        f"{build_cs.relative_to(ROOT)}: module '{module}' declares dependency "
                        f"on '{other}' (violates ADR-0001)"
                    )

        for path in iter_source_files(SOURCE / module, {".h", ".hpp", ".cpp", ".inl"}):
            for lineno, line in enumerate(
                path.read_text(encoding="utf-8", errors="replace").splitlines(), 1
            ):
                stripped = line.strip()
                if not stripped.startswith("#include"):
                    continue
                for other in forbidden:
                    if re.search(rf'#include\s+["<]{other}(/|\.h[">])', stripped):
                        fail(
                            f"{path.relative_to(ROOT)}:{lineno}: {module} includes '{other}' "
                            f"header (violates ADR-0001)"
                        )


SECRET_PATTERNS = (
    (re.compile(r"ghp_[A-Za-z0-9]{36}"), "GitHub classic personal access token"),
    (re.compile(r"github_pat_[A-Za-z0-9_]{20,}"), "GitHub fine-grained personal access token"),
    (re.compile(r"AKIA[0-9A-Z]{16}"), "AWS access key id"),
    (re.compile(r"-----BEGIN (RSA |EC |OPENSSH |DSA )?PRIVATE KEY-----"), "private key block"),
    (re.compile(r"xox[baprs]-[A-Za-z0-9-]{10,}"), "Slack token"),
)
FORBIDDEN_SUFFIXES = {".pem", ".key", ".pfx", ".p12", ".env"}
SKIP_DIRS = {".git", "Binaries", "Intermediate", "Saved", "DerivedDataCache", ".vs", ".idea"}
MAX_SCAN_BYTES = 2_000_000  # skip large binaries


def walk_repo():
    for path in ROOT.rglob("*"):
        if not path.is_file():
            continue
        rel = path.relative_to(ROOT)
        if any(part in SKIP_DIRS for part in rel.parts):
            continue
        yield path, rel


def check_secret_hygiene() -> None:
    for path, rel in walk_repo():
        rel_posix = rel.as_posix()
        if path.name == ".env" or path.suffix.lower() in FORBIDDEN_SUFFIXES:
            fail(f"{rel_posix}: forbidden secret-bearing file type")
            continue
        try:
            if path.stat().st_size > MAX_SCAN_BYTES:
                continue
            text = path.read_text(encoding="utf-8")
        except (OSError, UnicodeDecodeError):
            continue
        for pattern, label in SECRET_PATTERNS:
            if pattern.search(text):
                fail(f"{rel_posix}: possible {label} committed")


def main() -> int:
    check_module_declarations()
    check_module_boundaries()
    check_secret_hygiene()

    if FAILS:
        print("repo-guard: FAILED")
        for message in FAILS:
            print(f"  - {message}")
        return 1
    print("repo-guard: OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
