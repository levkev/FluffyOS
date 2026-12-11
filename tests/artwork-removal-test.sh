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
cmp -- "$test_root/admin-locker" "$locker"