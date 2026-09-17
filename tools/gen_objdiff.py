#!/usr/bin/env python3
"""Generate objdiff config file.

The config will need to be regenerated after adding or removing source files.
"""

import argparse
import glob
import json
from pathlib import Path

# Read using `mips-linux-gnu-readelf -S`
OVERLAYS = [
    "global_asm",
    "menu",
    "multiplayer",
    "minecart",
    "race",
    "bonus",
    "critter",
    "arcade",
    "jetpac",
    "boss",
    "dk64_boot",
]

REPO_ROOT = Path(__file__).resolve().parent.parent

# decomp.me scratch settings
SCRATCH_PLATFORM = "n64"
SCRATCH_COMPILER = "ido5.3"
SCRATCH_PRESET_ID = 30  # dk64 decomp.me ID


def get_category(src: str) -> str:
    parts = src.split("/")
    if len(parts) >= 2 and parts[1] in OVERLAYS:
        return parts[1]
    return "boot"


def main():
    args = argparse.ArgumentParser(description=__doc__)
    args.add_argument("--version", default="us", help="ROM version (default: us)")
    args.add_argument("-o", "--output", default="objdiff.json", help="output path")
    args = args.parse_args()

    build_dir = f"build/{args.version}"
    units = []
    cats_seen = set()

    srcs = sorted((REPO_ROOT / "src").glob("**/*.c"))
    for abs_src in srcs:
        src = abs_src.relative_to(REPO_ROOT).as_posix()
        obj = f"{build_dir}/{src}.o"
        cat = get_category(src)
        cats_seen.add(cat)
        name = abs_src.relative_to(REPO_ROOT / "src").with_suffix("").as_posix()
        units.append(
            {
                "name": name,
                "target_path": f"expected/{obj}",
                "base_path": obj,
                "metadata": {
                    "source_path": src,
                    "progress_categories": [cat],
                },
                "scratch": {
                    "platform": SCRATCH_PLATFORM,
                    "compiler": SCRATCH_COMPILER,
                    "preset_id": SCRATCH_PRESET_ID,
                },
            }
        )

    cfg = {
        "$schema": "https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json",
        "custom_make": "make",
        "custom_args": [f"VERSION={args.version}"],
        "build_target": False,
        "build_base": True,
        "watch_patterns": [
            "*.c",
            "*.h",
            "*.s",
            "*.S",
            "*.inc",
            "*.py",
            "*.yaml",
            "*.yml",
            "*.txt",
        ],
        "ignore_patterns": ["build/**/*", "expected/**/*"],
        "units": units,
        "progress_categories": [
            {"id": o, "name": o} for o in OVERLAYS if o in cats_seen
        ],
    }

    out = REPO_ROOT / args.output
    with open(out, "w") as f:
        json.dump(cfg, f, indent=2)
        f.write("\n")
    print(f"Created objdiff config at {out}")


if __name__ == "__main__":
    main()
