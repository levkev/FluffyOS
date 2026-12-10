#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C

[[ $# == 3 ]] || { printf '%s\n' 'Usage: brand-live-plymouth.sh IMAGE_ROOT BASE_INITRD OUTPUT_INITRD' >&2; exit 1; }
root=$(realpath -e -- "$1")
base=$(realpath -e -- "$2")
output=$(realpath -m -- "$3")
config=$(cd -- "$(dirname -- "$0")/../config/live" && pwd)
themes=usr/share/plymouth/themes
spinner=$root/$themes/spinner
logo=$config/plymouth-watermark.png

[[ -f $base && ! -e $output && ! -L $output && -s $logo && -f $spinner/throbber-0001.png ]] ||
    { printf '%s\n' 'Expected the source initrd, spinner assets, icon and a fresh output path' >&2; exit 1; }
mkdir -- "$root/$themes/fluffyos" "$root/$themes/fluffyos-text"
cp -- "$spinner"/*.png "$root/$themes/fluffyos/"
install -m 0644 -- "$logo" "$root/$themes/fluffyos/watermark.png"
install -m 0644 -- "$config/fluffyos.plymouth" "$root/$themes/fluffyos/fluffyos.plymouth"
install -m 0644 -- "$config/fluffyos-text.plymouth" "$root/$themes/fluffyos-text/fluffyos-text.plymouth"

for pair in default:fluffyos text:fluffyos-text; do
    link=${pair%:*}
    theme=${pair#*:}
    chroot "$root" update-alternatives --install "/$themes/$link.plymouth" "$link.plymouth" \
        "/$themes/$theme/$theme.plymouth" 200
    chroot "$root" update-alternatives --set "$link.plymouth" "/$themes/$theme/$theme.plymouth"
done

# Append a separate newc archive so the original microcode and live hooks stay intact.
overlay=$(mktemp -d -- "$(dirname -- "$output")/.plymouth.XXXXXXXX")
trap 'rm -rf -- "$overlay"' EXIT
mkdir -p -- "$overlay/$themes"
cp -a -- "$root/$themes/fluffyos" "$root/$themes/fluffyos-text" "$overlay/$themes/"
ln -s -- "/$themes/fluffyos/fluffyos.plymouth" "$overlay/$themes/default.plymouth"
ln -s -- "/$themes/fluffyos-text/fluffyos-text.plymouth" "$overlay/$themes/text.plymouth"
size=$(stat -c %s -- "$base")
{
    cat -- "$base"
    head -c "$(( (4 - size % 4) % 4 ))" /dev/zero
    (
        cd -- "$overlay"
        find "$themes" -mindepth 1 -print0 | sort -z |
            cpio --quiet --null --reproducible --owner 0:0 -o -H newc
    )
} > "$output"
