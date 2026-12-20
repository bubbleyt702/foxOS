# FoxOS v0.1 installer foundation

FoxOS v0.1 establishes the first safe deployment-planning layer for the future PS4 PKG installer.

This is **not yet a bootable Linux image or a finished PS4 PKG installer**. It does not repartition disks, format filesystems, download an OS image, or modify boot configuration. Those operations are intentionally excluded until the exact PS4 Linux storage and boot environment can be verified.

## Included

- Storage allocation presets: 32, 64, 128, 256 and 512 GiB.
- Arbitrary custom allocation in whole GiB.
- Capacity validation before an install plan is accepted.
- Machine-readable JSON output for later installer UI integration.
- No disk writes and no changes to existing Linux distributions.

## Try it

```sh
python3 scripts/foxos-install-plan.py --available-gib 200 --size-gib 69
```

Or choose a preset:

```sh
python3 scripts/foxos-install-plan.py --available-gib 200 --preset 64
```

The planner reports the selected allocation and remaining capacity. It is a planning/validation component only; it does not reserve or allocate storage.

## Isolation rule

FoxOS must install alongside existing distributions, never replace them. A future installer must verify the target filesystem and a FoxOS-owned destination before writing. It must stop if it cannot prove the destination is safe. v0.1 does not touch partitions, boot files, kernels, initramfs files, or other distributions.
