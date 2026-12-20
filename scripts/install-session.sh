#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BIN="$HOME/.local/bin"
CONFIG="$HOME/.config"
DATA="$HOME/.local/share/applications"

mkdir -p "$BIN" "$CONFIG/openbox" "$CONFIG/tint2" "$CONFIG/foxos" "$DATA"

backup_file() {
    local target="$1"
    if [ -e "$target" ] && [ ! -e "$target.foxos-backup" ]; then
        cp -a "$target" "$target.foxos-backup"
    fi
}

backup_file "$CONFIG/openbox/rc.xml"
backup_file "$CONFIG/openbox/autostart"
backup_file "$CONFIG/tint2/tint2rc"

install -m 755 "$ROOT/scripts/fox-start" "$BIN/fox-start"
install -m 755 "$ROOT/scripts/fox-settings" "$BIN/fox-settings"
install -m 755 "$ROOT/scripts/fox-session" "$BIN/fox-session"
install -m 644 "$ROOT/linux/psxitarch/openbox/rc.xml" "$CONFIG/openbox/rc.xml"
install -m 755 "$ROOT/linux/psxitarch/openbox/autostart" "$CONFIG/openbox/autostart"
sed "s|@HOME@|$HOME|g" "$ROOT/linux/psxitarch/tint2/tint2rc" > "$CONFIG/tint2/tint2rc"

cat > "$DATA/fox-start.desktop" <<'DESKTOP'
[Desktop Entry]
Type=Application
Name=Applications
Comment=Search and launch installed applications
Exec=fox-start
Icon=applications-system
Terminal=false
Categories=System;
DESKTOP

cat > "$DATA/fox-settings.desktop" <<'DESKTOP'
[Desktop Entry]
Type=Application
Name=Settings
Comment=Configure the Linux desktop using installed settings tools
Exec=fox-settings
Icon=preferences-system
Terminal=false
Categories=Settings;
DESKTOP

cat > "$DATA/foxos-pcmanfm.desktop" <<'DESKTOP'
[Desktop Entry]
Type=Application
Name=PCManFM
Comment=Browse files and folders
Exec=pcmanfm
Icon=system-file-manager
Terminal=false
Categories=System;FileManager;
DESKTOP

chmod 644 "$DATA/fox-start.desktop" "$DATA/fox-settings.desktop" "$DATA/foxos-pcmanfm.desktop"

cat <<'MESSAGE'
FoxOS session files installed.

Required commands: openbox-session, tint2, rofi, pcmanfm.
Optional integrations: picom, feh, lxappearance, arandr, xfce4-settings,
pavucontrol, nm-connection-editor and xfce4-taskmanager.

Add ~/.local/bin to PATH if it is not already present.
Start the session from an X session with:
  ~/.local/bin/fox-session

Your existing Openbox/tint2 configuration was backed up when applicable
using the .foxos-backup suffix. This installer does not change .xinitrc,
your login manager, kernel, boot files, or package database.
MESSAGE
