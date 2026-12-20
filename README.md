# FoxOS

**A Linux-based desktop operating system project for PlayStation 4 Linux.**

FoxOS aims to provide a modern desktop experience inspired by Ubuntu and Windows 11 while keeping upstream Linux applications independent and properly branded. Firefox remains Firefox; VLC remains VLC.

## FoxOS v0.1 — PS4 desktop preview

The v0.1 release candidate is a native PS4 SDL2 desktop-shell preview packaged as a standard homebrew PKG. It provides a graphical desktop mock-up with a taskbar, launcher menu, desktop icons, and basic keyboard, mouse, and DualShock 4 menu navigation.

**This is not a bootable Linux distribution or the FoxOS Linux installer.** The Files, Settings, and About entries are visual preview items and do not yet launch full applications. The separate storage planner in `foxos-installer/` only validates a proposed allocation; it does not modify storage or install Linux.

The package is built by the manual GitHub Actions workflow **Build FoxOS v0.1 PS4 PKG**. The resulting artifact is named `FoxOS-v0.1-PS4-PKG` and contains `FoxOS-v0.1.pkg`.

## Project direction

FoxOS is intended to run as a real Linux userspace on PS4 hardware. The long-term goal is a reproducible FoxOS Linux image with its own desktop environment, system settings, application integration and utilities.

A PS4 PKG is a native PS4 application; it cannot by itself replace PS4 firmware or boot a complete Linux OS. A Linux image and compatible PS4 Linux boot infrastructure are separate milestones.

## Architecture

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for the architecture proposal, candidate desktop components, licensing, compatibility risks and development milestones.

## Target platform

- PlayStation 4 homebrew for the v0.1 desktop preview
- Long-term target: PS4 Linux with a compatible kernel and Mesa graphics stack
- 1920×1080 logical desktop layout
- Keyboard, mouse and DualShock 4 input, subject to runtime support

## Testing status

A successful GitHub Actions build validates the package structure, not real-console runtime behavior. The PKG must still be tested on a compatible jailbroken PS4 before claiming hardware compatibility. No claim is made here that v0.1 boots Linux or that every input device works on every console.

## License

FoxOS-owned code is licensed under GNU GPL v3. See [LICENSE](LICENSE). Third-party software retains its own names, copyright notices and licenses.
