#!/bin/sh
set -eu

repo=$(CDPATH='' cd -- "$(dirname -- "$0")/.." && pwd)
test_root=$(mktemp -d)
trap 'rm -rf -- "$test_root"' EXIT
postrm=$repo/debian/fluffyos-wallpapers.postrm
config=$repo/config/live
sddm=$test_root/etc/sddm.conf.d/40-fluffyos-theme.conf
locker=$test_root/etc/xdg/kscreenlockerrc

# A package-only installation has no image-installed settings.
DPKG_ROOT=$test_root sh "$postrm" remove
test ! -e "$sddm"
test ! -e "$locker"

mkdir -p -- "$(dirname -- "$sddm")" "$(dirname -- "$locker")"
cp -- "$config/sddm.conf" "$sddm"
cp -- "$config/kscreenlockerrc" "$locker"
DPKG_ROOT=$test_root sh "$postrm" upgrade 0.1.0~dev49
cmp -- "$config/sddm.conf" "$sddm"
cmp -- "$config/kscreenlockerrc" "$locker"

DPKG_ROOT=$test_root sh "$postrm" remove
test ! -e "$sddm"
test ! -e "$locker"
DPKG_ROOT=$test_root sh "$postrm" remove

cp -- "$config/sddm.conf" "$sddm"
cp -- "$config/kscreenlockerrc" "$locker"
printf '%s\n' 'SlideShow=false' >> "$locker"
cp -- "$locker" "$test_root/admin-locker"
DPKG_ROOT=$test_root sh "$postrm" remove
test ! -e "$sddm"
cmp -- "$test_root/admin-locker" "$locker"

ln -s -- "$config/sddm.conf" "$sddm"
DPKG_ROOT=$test_root sh "$postrm" remove
test -L "$sddm"
cmp -- "$config/sddm.conf" "$sddm"

theme_postrm=$repo/debian/fluffyos-plasma-theme.postrm
kdeglobals=$test_root/etc/xdg/kdeglobals
record=$test_root/var/lib/fluffyos/image-kdeglobals
mkdir -p -- "$(dirname -- "$record")"
printf '%s\n' '[KDE]' 'LookAndFeelPackage=org.fluffyos.neon' > "$kdeglobals"

# Package-only installations and upgrades keep the user's system default.
DPKG_ROOT=$test_root sh "$theme_postrm" remove
test -s "$kdeglobals"
cp -- "$kdeglobals" "$record"
DPKG_ROOT=$test_root sh "$theme_postrm" upgrade
cmp -- "$record" "$kdeglobals"
DPKG_ROOT=$test_root sh "$theme_postrm" remove
test ! -e "$kdeglobals"
test ! -e "$record"
DPKG_ROOT=$test_root sh "$theme_postrm" remove

# Preserve edits made after the builder wrote the original default.
printf '%s\n' '[KDE]' 'LookAndFeelPackage=org.fluffyos.neon' > "$record"
printf '%s\n' '[KDE]' 'LookAndFeelPackage=org.kubuntu.desktop' > "$kdeglobals"
cp -- "$kdeglobals" "$test_root/admin-kdeglobals"
DPKG_ROOT=$test_root sh "$theme_postrm" remove
cmp -- "$test_root/admin-kdeglobals" "$kdeglobals"
test ! -e "$record"

# A replacement symlink and its target survive the removal.
mv -- "$kdeglobals" "$test_root/kdeglobals-target"
ln -s -- "$test_root/kdeglobals-target" "$kdeglobals"
cp -- "$test_root/kdeglobals-target" "$record"
DPKG_ROOT=$test_root sh "$theme_postrm" remove
test -L "$kdeglobals"
cmp -- "$test_root/admin-kdeglobals" "$kdeglobals"
test ! -e "$record"
cmp -- "$test_root/admin-locker" "$locker"
