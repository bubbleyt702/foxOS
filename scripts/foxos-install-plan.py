#!/usr/bin/env python3
"""Validate a FoxOS storage allocation without modifying any storage."""

import argparse
import json
import sys

PRESETS_GIB = (32, 64, 128, 256, 512)


def build_plan(available_gib: int, requested_gib: int) -> dict:
    if available_gib < 1:
        raise ValueError("Available capacity must be at least 1 GiB.")
    if requested_gib < 1:
        raise ValueError("FoxOS allocation must be at least 1 GiB.")
    if requested_gib > available_gib:
        raise ValueError(
            f"Requested {requested_gib} GiB, but only {available_gib} GiB is available."
        )
    return {
        "product": "FoxOS",
        "release": "0.1",
        "mode": "planning-only",
        "allocation_gib": requested_gib,
        "available_gib": available_gib,
        "remaining_gib": available_gib - requested_gib,
        "storage_modified": False,
        "existing_distros_modified": False,
        "boot_configuration_modified": False,
    }


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Validate a FoxOS v0.1 storage allocation (no disk changes)."
    )
    parser.add_argument("--available-gib", type=int, required=True)
    choice = parser.add_mutually_exclusive_group(required=True)
    choice.add_argument("--size-gib", type=int, help="Custom allocation in GiB.")
    choice.add_argument("--preset", type=int, choices=PRESETS_GIB)
    args = parser.parse_args()

    requested = args.size_gib if args.size_gib is not None else args.preset
    try:
        plan = build_plan(args.available_gib, requested)
    except ValueError as exc:
        print(f"FoxOS: {exc}", file=sys.stderr)
        return 2

    print(json.dumps(plan, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
