# FoxOS desktop session for PSXITARCH

This is the first Linux desktop-session implementation. It layers a lightweight desktop on an existing PS4 Linux installation; it does not install a kernel, replace initramfs, alter boot files, or create a complete OS image.

## Candidate dependencies

Required:
- Xorg and xorg-xinit
- Openbox
- tint2
- Rofi
- PCManFM

Optional integrations:
- Picom (compositor effects)
- feh (wallpaper)
- lxappearance (GTK appearance)
- arandr (display layout)
- xfce4-settings (keyboard, mouse and settings panels)
- pavucontrol (audio controls)
- nm-connection-editor and nm-applet (NetworkManager integration)
- xfce4-taskmanager (system monitor)

Install packages using the package manager and repositories configured by the installed PSXITARCH image. Do not replace the PS4-specific kernel or Mesa packages with generic PC packages.

## Install

From the cloned FoxOS repository:

```sh
bash scripts/install-session.sh
```

The installer copies the session scripts and Openbox/tint2 configuration into the current user's home directory. Existing Openbox/tint2 configuration is backed up with a `.foxos-backup` suffix. It deliberately does not edit `.xinitrc`, login-manager settings, boot files, kernel, initramfs or installed packages.

## Start FoxOS

Exit the current desktop session to a TTY, then start a new X session:

```sh
startx "$HOME/.local/bin/fox-session"
```

The FoxOS session adds `~/.local/bin` to its own PATH. It does not permanently change your shell profile.

Use Super+D for the application launcher, Super+E for PCManFM and Super+S for the settings hub. Alt+F4 closes the focused window. The panel is provided by tint2 and the window manager by Openbox.

## Current limitations

- This is an initial configuration-based desktop session, not yet a complete FoxOS shell.
- Settings opens real installed desktop settings tools; it does not yet implement every requested hardware setting.
- PCManFM is used as the existing file manager; it is not renamed or rebranded as Fox Explorer.
- Controller navigation depends on the Linux input driver and is not implemented in this first session.
- Notifications, drag-and-drop integration, custom window animations, app installation UI and a dedicated Fox Explorer remain future work.
- PS4 compatibility and frame pacing must be tested on the actual console.
