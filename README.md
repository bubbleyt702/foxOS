# FoxOS

**A native, Windows 11-inspired desktop environment for jailbroken PlayStation 4.**

FoxOS is an experimental PS4 homebrew desktop shell. It is designed for mouse, keyboard, and DualShock 4 controller input, with a native SDL2 interface built using the OpenOrbis PS4 toolchain.

## Current development target

The first milestone is a native desktop shell with:
- Desktop workspace and application shortcuts
- Start menu and taskbar
- Mouse and keyboard interaction
- DualShock 4 navigation
- A scalable 16:9 interface

## Architecture

- **Platform:** PlayStation 4 homebrew
- **Language:** C++
- **UI/input layer:** SDL2
- **Toolchain:** OpenOrbis
- **Build:** GitHub Actions
- **Package:** PS4 PKG

## Build

Push to `main`, then open **Actions → Build FoxOS**. Download the generated PKG from the workflow artifacts.

A successful CI build confirms that the package was created and structurally validated. It does not confirm runtime compatibility. Test on the target console before treating a build as working.

## License

FoxOS is distributed under the GNU General Public License v3.0. See [LICENSE](LICENSE).

Third-party components retain their own copyright and license notices.
