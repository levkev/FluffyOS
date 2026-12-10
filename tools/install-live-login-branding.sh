#!/usr/bin/env bash
set -euo pipefail

[[ $# == 1 ]] || { printf '%s\n' 'Usage: install-live-login-branding.sh IMAGE_ROOT' >&2; exit 1; }
root=$(realpath -e -- "$1")
config=$(cd -- "$(dirname -- "$0")/../config/live" && pwd)
themes=$root/usr/share/sddm/themes
theme=$themes/fluffyos
icon=$root/usr/share/pixmaps/org.fluffyos.Hub.png
lock=$root/etc/xdg/kscreenlockerrc
sddm=$root/etc/sddm.conf.d/40-fluffyos-theme.conf

for path in "$theme" "$lock" "$sddm"; do
    if [[ -e $path || -L $path ]]; then
        printf 'The image already contains %s\n' "$path" >&2
        exit 1
    fi
done
if [[ ! -f $themes/kubuntu/Main.qml || ! -f $themes/kubuntu/theme.conf ||
      ! -f $root/etc/skel/.face || -L $root/etc/skel/.face || ! -s $icon ]]; then
    printf '%s\n' 'The image is missing the Kubuntu greeter, account defaults or FluffyOS icon' >&2
    exit 1
fi

# Reuse the shipped greeter so upstream fixes also apply to FluffyOS.
mkdir -p -- "$theme/faces"
for path in "$themes/kubuntu"/*.qml "$themes/kubuntu/theme.conf"; do
    ln -s -- "../kubuntu/${path##*/}" "$theme/"
done
ln -s -- ../../../wallpapers/FluffyNeonCity/contents/images/1672x941.png "$theme/preview.png"
install -m 0644 -- "$config/sddm-theme.metadata" "$theme/metadata.desktop"
install -m 0644 -- "$config/sddm-theme.conf.user" "$theme/theme.conf.user"
install -m 0644 -- "$icon" "$theme/faces/.face.icon"
install -m 0644 -- "$icon" "$root/etc/skel/.face"
install -m 0644 -- "$config/kscreenlockerrc" "$lock"
install -m 0644 -- "$config/sddm.conf" "$sddm"
