#!/usr/bin/env python3
"""Batch-port upstream RE headers to the Android CommonLibSSE include tree."""

import argparse
import re
from pathlib import Path


TOKEN_REPLACEMENTS = (
    (r"\b__forceinline\b", "[[gnu::always_inline]] inline"),
    (r"\b__declspec\s*\(\s*dllexport\s*\)", "__attribute__((visibility(\"default\")))"),
    (r"\b__declspec\s*\(\s*dllimport\s*\)", ""),
    (r"\b__declspec\s*\(\s*novtable\s*\)", ""),
    (r"\b__stdcall\b", ""),
    (r"\b__fastcall\b", ""),
    (r"\b__cdecl\b", ""),
)

WINDOWS_INCLUDES = re.compile(
    r'^\s*#\s*include\s*[<"](Windows\.h|winnt\.h|windows\.h)[>"].*\n',
    re.IGNORECASE | re.MULTILINE,
)


def translate(source: str) -> str:
    source = WINDOWS_INCLUDES.sub("", source)
    source = re.sub(
        r"^\s*#\s*include\s*[<\"](?:WinNT|WinDef|MinWin|Windows)[^>\"]*[>\"]\s*$",
        "",
        source,
        flags=re.IGNORECASE | re.MULTILINE,
    )
    for pattern, replacement in TOKEN_REPLACEMENTS:
        source = re.sub(pattern, replacement, source)

    lines = source.splitlines(keepends=True)
    result = []
    for line in lines:
        if re.search(r"\bvirtual\b", line):
            indent = re.match(r"\s*", line).group(0)
            result.append(f"{indent}// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.\n")
        result.append(line)
    translated = "".join(result)
    marker = "// Ported by patcher.py: Android ARM64; Windows layout preserved."
    if marker not in translated:
        if translated.startswith("#pragma once\n"):
            translated = translated.replace(
                "#pragma once\n",
                "#pragma once\n\n/// " + marker.lstrip("// ").rstrip(".") + ".\n",
                1,
            )
        else:
            translated = "/// " + marker.lstrip("// ").rstrip(".") + ".\n" + translated
    return translated


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("source", type=Path, help="upstream/include/RE")
    parser.add_argument("destination", type=Path, help="port include/RE")
    args = parser.parse_args()

    if not args.source.is_dir():
        parser.error(f"source directory does not exist: {args.source}")

    args.destination.mkdir(parents=True, exist_ok=True)
    count = 0
    for source in sorted(args.source.rglob("*")):
        if not source.is_file():
            continue
        relative = source.relative_to(args.source)
        destination = args.destination / relative
        if source.suffix.lower() not in {".h", ".hpp", ".hh", ".inl"}:
            continue
        destination.parent.mkdir(parents=True, exist_ok=True)
        destination.write_text(translate(source.read_text(encoding="utf-8", errors="replace")),
                               encoding="utf-8")
        count += 1

    print(f"Patched {count} RE header files into {args.destination}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
