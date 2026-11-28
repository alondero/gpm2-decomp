"""Scan exported Ghidra assembly for direct driver-table field references.

The output is evidence for layout work, not proof of field meaning. Indexed x86
instructions often still contain a first-record address such as 0x006adb52;
this tool groups those references by driver-table offset.
"""
from __future__ import annotations

import argparse
import re
from collections import defaultdict
from pathlib import Path

DRIVER_BASE = 0x006ADB20
DRIVER_STRIDE = 0xAE
DRIVER_COUNT = 78
REF_RE = re.compile(r"\b(006ad[bc][0-9a-f]{2}|006b10[0-9a-f]{2})\b", re.IGNORECASE)


def driver_offset(address: int) -> int | None:
    delta = address - DRIVER_BASE
    if 0 <= delta < DRIVER_COUNT * DRIVER_STRIDE:
        return delta % DRIVER_STRIDE
    return None


def scan(directory: Path) -> dict[int, list[str]]:
    uses: dict[int, set[str]] = defaultdict(set)
    for path in sorted(directory.glob("fn_*.asm.tsv")):
        for line in path.read_text(errors="replace").splitlines()[1:]:
            parts = line.split("\t")
            if len(parts) < 3:
                continue
            instruction_va = parts[1]
            instruction = parts[2]
            for match in REF_RE.finditer(line):
                address = int(match.group(1), 16)
                offset = driver_offset(address)
                if offset is not None:
                    uses[offset].add(f"{path.stem}:{instruction_va} {instruction}")
    return {offset: sorted(items) for offset, items in sorted(uses.items())}


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("directory", nargs="?", default="analysis/ghidra/baseline-initial/functions")
    parser.add_argument("--format", choices=("text", "markdown"), default="text")
    args = parser.parse_args()
    uses = scan(Path(args.directory))
    if args.format == "markdown":
        print("| Offset | Direct reference count | Example uses |")
        print("|---:|---:|---|")
    for offset, items in uses.items():
        examples = "; ".join(items[:4])
        if args.format == "markdown":
            print(f"| +0x{offset:02x} | {len(items)} | `{examples}` |")
        else:
            print(f"+0x{offset:02x}: {len(items)} reference(s): {examples}")


if __name__ == "__main__":
    main()
