# FoxOS Debian foundation

This directory defines the Debian userspace foundation for the separate
`FoxOS-Debian.pkg` distribution package.

## Upstream components

FoxOS does not reimplement Debian. The build uses:

- Debian's official `debootstrap` to create a minimal Debian 13 (Trixie)
  amd64 root filesystem from the official Debian archive.
- Debian archive packages for Openbox, tint2, Rofi, PCManFM and
  XFCE Terminal.

These remain upstream applications. Their names, licenses and copyright
notices must be preserved. FoxOS-specific branding and session configuration
will be layered on top in later milestones.

## Current milestone

`scripts/build-debian-rootfs.sh` creates a reproducible base userspace
archive in CI. It intentionally does **not**:

- install or replace a Linux kernel, initramfs, bootloader or firmware;
- install generic Mesa or an X server that could conflict with the PS4's
  existing console-specific graphics stack;
- partition, format, resize or mount user storage;
- modify an existing Linux distribution or its boot configuration;
- claim that the resulting archive can boot on a PS4 by itself.

The archive is a build artifact for development, not a ready-to-install PS4
package. The next stage is to integrate it with a verified PS4 Linux base and
then create the separate native PS4 PKG installer.

## Target and compatibility

The initial rootfs target is amd64, matching the PS4 CPU architecture.
Architecture match alone does not establish PS4 compatibility. The user's
existing PS4 Linux kernel, initramfs, GPU driver and Mesa stack must be
preserved and tested before a runtime installer is implemented.

## Licensing

Debian and desktop components retain their respective upstream licenses.
FoxOS must ship the relevant copyright and license notices with redistributed
packages. Do not relicense third-party software as FoxOS code.
