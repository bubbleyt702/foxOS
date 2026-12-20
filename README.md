# FoxOS

**A Linux-based desktop operating system project for PlayStation 4 Linux.**

FoxOS aims to provide a modern desktop experience inspired by Ubuntu and Windows 11 while keeping upstream Linux applications independent and properly branded. Firefox remains Firefox; VLC remains VLC.

## Project direction

FoxOS is intended to run as a real Linux userspace on PS4 hardware. The long-term goal is a reproducible FoxOS Linux image with its own desktop environment, system settings, application integration and utilities.

The repository currently contains an earlier native PS4 SDL2 desktop prototype and an OpenOrbis PKG workflow. That prototype is preserved as project history; a PS4 PKG is not a Linux operating-system image.

The first Linux milestone will be an installable desktop session for a known-working PS4 Linux installation. A standalone bootable image will follow after the exact console kernel, initramfs, Mesa graphics stack, firmware and boot method have been verified.

## Architecture

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for:
- Existing repository audit
- Proposed Linux desktop architecture
- Window manager, panel and launcher candidates
- Settings and application integration design
- Filesystem and input plans
- Third-party component licenses
- PS4 compatibility risks and development milestones

## Target platform

- PlayStation 4 Linux, x86-64
- PS4-compatible kernel and Mesa graphics stack
- 1920×1080 display target where supported
- 58–60 FPS desktop target, to be measured on real hardware
- Keyboard, mouse and DualShock 4 input, subject to Linux driver support

## Important

A successful GitHub Actions build does not prove that an image boots on PS4 hardware. Runtime compatibility, GPU acceleration, input, audio, network and frame pacing must be tested on the target console.

## FoxOS v0.1

The first v0.1 implementation adds a non-destructive storage allocation planner for the future installer. It supports preset and custom GiB values, validates available capacity, and emits a JSON install plan. It does not yet create partitions, install a Linux image, or produce the final FoxOS PS4 PKG. See [foxos-installer/README.md](foxos-installer/README.md).

## License

FoxOS-owned code is licensed under GNU GPL v3. See [LICENSE](LICENSE). Third-party software retains its own names, copyright notices and licenses.
