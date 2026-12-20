# FoxOS Architecture and Compatibility Plan

## Project direction

FoxOS is a Linux-based desktop operating system/distribution for PlayStation 4 Linux. It is not a PS4 PKG pretending to be a complete operating system. The desktop session and applications run inside a real Linux userspace.

The initial strategy is to build a FoxOS desktop layer that can be installed on top of a known-working PS4 Linux distribution. A standalone bootable image comes later, after the target kernel, initramfs, firmware, root filesystem, GPU driver and boot path have been verified on the target console.

## Existing repository audit

The initial repository contains:

- `src/main.cpp`: an SDL2 desktop mock-up with a wallpaper, three icons, a taskbar, a basic Start Menu, and basic keyboard, mouse and SDL game-controller event handling.
- `Makefile`: an OpenOrbis/FreeBSD-targeted PS4 ELF and PKG build.
- `project.mk`: PS4 package metadata.
- `.github/workflows/build.yml`: downloads OpenOrbis and the PS4 SDL2 port, then packages a PS4 PKG.
- `assets/icon0.svg`: FoxOS application icon.
- `LICENSE`: GPL-3.0.

The current code is a useful prototype and is preserved as project history. It is not a Linux desktop environment: it does not launch Linux applications, manage real Linux windows, browse the Linux filesystem, or expose Linux system services. The existing PKG workflow builds a native PS4 application, not a Linux operating-system image.

## Target architecture

### Platform layer

- Use the Linux kernel, initramfs, firmware and boot method already proven on the target PS4.
- Use a PS4-compatible Mesa build and matching kernel graphics support.
- Keep console-specific kernel, southbridge, GPU and boot configuration separate from the desktop.
- Initially support an installable desktop layer for an existing PS4 Linux installation; do not bundle or replace the user's kernel until hardware compatibility is confirmed.

### Desktop session (initial candidate)

- Xorg: display server, subject to the installed PS4 Linux image's support.
- Openbox: lightweight X11 window manager.
- tint2: panel, task list and system tray.
- Rofi: application launcher and search.
- Picom: optional compositor effects; disable expensive blur by default.
- PCManFM: existing file manager for the first functional file-browsing integration.
- Firefox and other Linux applications remain upstream applications with their own names, icons, packages and licenses.

This is a candidate stack, not a claim that each component has already been tested on the target console. If the installed Linux image already provides a stable desktop stack, prefer integrating with it over replacing it.

### FoxOS-owned components

- `fox-session`: session startup, configuration and graceful shutdown.
- `fox-shell`: desktop background, panel integration, launcher integration, notification entry points and keyboard/controller navigation.
- `fox-settings`: settings UI backed by real system configuration tools and APIs.
- `fox-explorer`: only build a custom file manager if the chosen Linux file manager cannot meet the requirements; otherwise integrate the existing manager.
- `fox-appcenter`: discover and launch installed applications through standard desktop-entry metadata. Package installation/removal must use the distribution package manager and require explicit user confirmation.
- `fox-system`: read-only system information and monitoring interfaces. Avoid privileged operations in the desktop shell.

## Application integration

Applications are independent processes launched from standard `.desktop` entries. FoxOS must not rename or rebrand Firefox, VLC, LibreOffice or other upstream software. The launcher reads desktop-entry metadata, icons, categories and executable commands. Window tracking uses X11/EWMH initially; a later Wayland backend can be added behind the same application/window interface.

## Settings architecture

Settings are grouped into independent pages:

- Personalization: wallpaper, theme, accent and panel layout.
- Display: available modes and scaling reported by the active display stack.
- Input: XInput/libinput mouse and keyboard configuration; controller mapping through Linux input/SDL where supported.
- System: kernel, CPU, memory, process and storage information.
- Network: NetworkManager status and connections when NetworkManager is installed.
- Sound: PipeWire or PulseAudio controls, depending on the base image.
- Storage: mounted filesystems, usage and removable-device status.

Settings pages must call real system APIs or tools and report unsupported controls honestly. Do not display fabricated sensor values or pretend to change hardware settings that the kernel/driver does not expose.

## Filesystem integration

- Use GIO and standard Linux filesystem APIs.
- Respect Unix permissions and mount state.
- Support create, rename, copy, move, delete, search and properties.
- Detect removable media through udev/udisks2 when available.
- Open files through MIME associations and desktop entries.
- Do not run the file manager as root.

## Input and accessibility

- USB mouse and keyboard use the Linux input stack.
- DualShock 4 support depends on the active kernel driver and whether the controller is connected over USB or Bluetooth.
- All shell functions must have keyboard navigation and shortcuts.
- Controller navigation is an additional input method, not a replacement for keyboard accessibility.
- Pointer size and sensitivity must be changed through supported desktop/input settings.

## Reusable components and licensing

The following are candidates. Confirm the exact upstream version, license file, dependencies and notices before vendoring or modifying source code.

| Component | Intended use | Upstream license (verify at integration) |
|---|---|---|
| Openbox | X11 window manager | GPL-2.0-or-later |
| tint2 | Panel and taskbar | GPL-2.0 |
| Rofi | Launcher and search | MIT |
| PCManFM | File manager | GPL-2.0-or-later |
| Picom | Optional X11 compositor | MPL-2.0 |
| Firefox | Web browser package | MPL-2.0 |
| Mesa | OpenGL/Vulkan userspace drivers | MIT and other licenses; retain full upstream notices |
| Linux kernel | Kernel and hardware drivers | GPL-2.0-only with syscall-note exception and other notices |

Prefer distribution packages over copying third-party source into this repository. Keep third-party notices and license texts with any redistributed binaries or source. FoxOS's own code remains under the repository's GPL-3.0 license unless the project explicitly changes it.

## PS4 compatibility and performance

The PS4 is x86-64 hardware, but its boot path, southbridge, GPU and some devices require console-specific support. A desktop package built for an ordinary PC is not automatically compatible.

The PS4 Liverpool GPU needs a compatible PS4 Mesa userspace stack. Kernel and Mesa versions must be treated as a matched platform configuration. Audio, Wi-Fi, Bluetooth, USB, SATA and controller support must be verified against the exact console model and base Linux image.

The 1920x1080 output and 58-60 FPS desktop target are goals, not guarantees. Measure frame pacing and input latency on the actual console. Keep blur and animations optional, avoid unnecessary background daemons, and provide a low-effects profile.

The repository owner has reported a PS4 Slim CUH-2015A / Belize console on firmware 12.52. Current public Linux psX compatibility notes do not list Belize as a tested target. This is a compatibility gap to resolve with the user's already-working Linux installation and hardware diagnostics; it is not proof that all existing Belize Linux setups fail.

## Build and release strategy

1. Keep the current OpenOrbis PKG workflow isolated as a legacy prototype build until the Linux desktop layer has its own verified build.
2. Add reproducible packaging for FoxOS session/configuration files and desktop components.
3. Add CI checks for shell syntax, configuration validity, desktop-entry files, package manifests and license notices.
4. Build a root filesystem/image only after the target PS4 Linux base, kernel, Mesa, firmware and boot path are selected and verified.
5. Publish installable artifacts with checksums, dependency lists, installation instructions and rollback instructions.

A GitHub Actions build passing on an Ubuntu runner proves only that the build/package steps succeeded. It does not prove PS4 runtime compatibility or 58-60 FPS performance.

## First implementation milestone

The first real milestone is a Linux desktop session that can be installed on the user's existing PS4 Linux installation:

- Start an X11 session with Openbox.
- Display a working panel and application launcher.
- Launch installed applications from their desktop entries.
- Open the real file manager.
- Provide a FoxOS Settings window that changes at least wallpaper/theme and reports actual display/input/system information.
- Support keyboard and mouse; add DualShock 4 navigation after confirming the controller's Linux input device.
- Provide a clean exit/restart path and useful logs.

A bootable FoxOS image is a later milestone after this session works on the target console.
