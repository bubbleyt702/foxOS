#!/usr/bin/env bash
set -Eeuo pipefail

# Build a Debian userspace payload only. This script never touches host disks,
# partitions, boot files, or any pre-existing Linux installation.
#
# Usage:
#   sudo bash scripts/build-debian-rootfs.sh [empty-output-directory]
#
# The output directory must be absent or empty. The script refuses to erase it.

SUITE="trixie"
ARCH="amd64"
MIRROR="https://deb.debian.org/debian"
ROOTFS_DIR="${1:-$PWD/build/debian-rootfs}"
ARTIFACT_DIR="$PWD/build"
ARTIFACT="$ARTIFACT_DIR/FoxOS-Debian-rootfs-${SUITE}-${ARCH}.tar.xz"

if [[ "$(id -u)" -ne 0 ]]; then
  echo "ERROR: run this script as root (CI uses sudo)." >&2
  exit 1
fi

if ! command -v debootstrap >/dev/null 2>&1; then
  echo "ERROR: debootstrap is required." >&2
  exit 1
fi

mkdir -p "$ROOTFS_DIR"
if [[ -n "$(find "$ROOTFS_DIR" -mindepth 1 -maxdepth 1 -print -quit)" ]]; then
  echo "ERROR: output directory is not empty; refusing to overwrite it: $ROOTFS_DIR" >&2
  exit 1
fi

mkdir -p "$ARTIFACT_DIR"

cleanup() {
  rm -f "$ROOTFS_DIR/usr/sbin/policy-rc.d"
}
trap cleanup EXIT

echo "Creating Debian ${SUITE} ${ARCH} base userspace..."
debootstrap --arch="$ARCH" --variant=minbase "$SUITE" "$ROOTFS_DIR" "$MIRROR"

cat > "$ROOTFS_DIR/etc/apt/sources.list" <<EOF
deb $MIRROR $SUITE main contrib non-free-firmware
deb $MIRROR $SUITE-updates main contrib non-free-firmware
deb https://security.debian.org/debian-security $SUITE-security main contrib non-free-firmware
EOF

# Prevent package maintainer scripts from trying to start services in CI.
cat > "$ROOTFS_DIR/usr/sbin/policy-rc.d" <<'EOF'
#!/bin/sh
exit 101
EOF
chmod 0755 "$ROOTFS_DIR/usr/sbin/policy-rc.d"

# Provide DNS inside chroot without changing the host resolver configuration.
if [[ -f /etc/resolv.conf ]]; then
  cp /etc/resolv.conf "$ROOTFS_DIR/etc/resolv.conf"
fi

echo "Installing upstream desktop components..."
chroot "$ROOTFS_DIR" /usr/bin/env DEBIAN_FRONTEND=noninteractive \
  apt-get update

chroot "$ROOTFS_DIR" /usr/bin/env DEBIAN_FRONTEND=noninteractive \
  apt-get install -y --no-install-recommends \
    ca-certificates \
    dbus-x11 \
    fonts-dejavu-core \
    openbox \
    pcmanfm \
    rofi \
    tint2 \
    xfce4-terminal

chroot "$ROOTFS_DIR" apt-get clean
rm -rf "$ROOTFS_DIR/var/lib/apt/lists/"*

# Do not bundle host-specific kernel, initramfs, or bootloader files.
rm -f "$ROOTFS_DIR"/boot/vmlinuz* "$ROOTFS_DIR"/boot/initrd* "$ROOTFS_DIR"/boot/initramfs*

echo "Creating userspace archive..."
tar --numeric-owner --xattrs --acls -C "$ROOTFS_DIR" -cJf "$ARTIFACT" .
test -s "$ARTIFACT"

echo "Created: $ARTIFACT"
echo "This is a Debian userspace payload, not a bootable PS4 image or installer."
