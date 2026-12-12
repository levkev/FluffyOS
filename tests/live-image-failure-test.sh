#!/usr/bin/env bash
set -euo pipefail

if [[ $# != 3 || $EUID != 0 ]]; then
    printf 'Usage: sudo bash %s BASE.iso PACKAGE_DIR SCRATCH_DIR\n' "$0" >&2
    exit 2
fi

repo=$(cd -- "$(dirname -- "$0")/.." && pwd)
expected_software_properties=$(python3 -c 'import json, sys; print(json.load(open(sys.argv[1]))["imagePatches"]["software-properties"])' \
    "$repo/config/base-manifest.json")
export expected_software_properties
work=$(mktemp -d -- "$(realpath -e -- "$3")/fluffy-image-failure.XXXXXXXX")
trap 'rm -rf -- "$work"' EXIT
mkdir -- "$work/bin" "$work/output"
# The writer test only needs a file to reach the ISO-writing step.
cat > "$work/bin/mksquashfs" <<'EOF'
#!/usr/bin/env bash
set -euo pipefail
if ! grep -Fxq 'installEFIFallback: false' "$1/etc/calamares/modules/bootloader.conf"; then
    printf 'The live installer would overwrite the signed EFI fallback\n' >&2
    exit 1
fi
catalog=calamares-fluffyos_de.qm
test -s "$1/etc/calamares/branding/fluffyos/lang/$catalog"
cmp -- "$1/usr/share/calamares/fluffyos/$catalog" "$1/etc/calamares/branding/fluffyos/lang/$catalog"
partitions=$1/etc/calamares/modules/partition.conf
grep -Fxq 'defaultFileSystemType: "ext4"' "$partitions"
grep -Fxq 'availableFileSystemTypes: ["ext4"]' "$partitions"
grep -Fxq 'enableLuksAutomatedPartitioning: true' "$partitions"
grep -Fxq 'luksGeneration: luks2' "$partitions"
chroot "$1" /usr/bin/env PATH=/usr/sbin:/usr/bin:/sbin:/bin:/usr/games \
    /bin/sh -ec 'test -x "$(command -v steam)"'
test -f "$1/usr/share/applications/steam.desktop"
test -e "$1/usr/lib/i386-linux-gnu/libvulkan.so.1"
test -e "$1/usr/lib/i386-linux-gnu/libEGL_mesa.so.0"
grep -Fxq i386 "$1/var/lib/dpkg/arch"
[[ $(chroot "$1" dpkg-query -W -f '${Version}' software-properties-qt) == "$expected_software_properties" ]]
printf 'Squashfs placeholder for the writer failure test\n' > "$2"
EOF
cat > "$work/bin/xorriso" <<'EOF'
#!/usr/bin/env bash
printf 'Injected xorriso write failure\n' >&2
exit 73
EOF
chmod +x -- "$work/bin/"*
status=0
PATH="$work/bin:$PATH" bash "$repo/tools/build-live-image.sh" \
    "$1" "$2" "$work/output/test.iso" > "$work/build.log" 2>&1 || status=$?
if [[ $status != 73 || -n $(find "$work/output" -mindepth 1 -print -quit) ]] ||
        ! grep -Fxq 'Injected xorriso write failure' "$work/build.log"; then
    cat -- "$work/build.log" >&2
    printf 'The failed writer returned %s or left files in its output directory\n' "$status" >&2
    exit 1
fi
printf 'The failed writer returned 73 and its staging and output were cleaned\n'
