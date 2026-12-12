#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C

die() {
    printf '%s\n' "$*" >&2
    exit 1
}

[[ $# == 3 ]] || die "Usage: build-live-image.sh BASE.iso PACKAGE_DIR OUTPUT.iso"
[[ $EUID == 0 ]] || die "Run this builder with sudo"
[[ $(dpkg --print-architecture) == amd64 ]] || die "An amd64 Debian-family build host is required"

build_image() {
    local repo base packages output iso squash root audit identity name version arch key input
    local expected actual file package_version="" installer_version chooser_version workspace_version software_properties_version path hash
    local -a debs=() install_paths=()
    local -A wanted=() seen=() locked_hash=()
    repo=$(cd -- "$(dirname -- "$0")/.." && pwd)
    base=$(realpath -e -- "$1")
    packages=$(realpath -e -- "$2")
    output=$(realpath -m -- "$3")
    [[ -f $base && -d $packages && -d $(dirname -- "$output") && $output == *.iso ]] ||
        die "Provide a base ISO, a package directory, and a new .iso path in an existing directory"
    for path in "$output" "$output.sha256" "$output.inputs.txt"; do
        [[ ! -e $path && ! -L $path ]] || die "Output already exists: $path"
    done

    expected=$(python3 -c 'import json, sys; print(json.load(open(sys.argv[1]))["image"]["sha256"])' \
        "$repo/config/base-manifest.json")
    actual=$(sha256sum < "$base")
    [[ ${actual%% *} == "$expected" ]] || die "Base ISO checksum does not match config/base-manifest.json"
    while IFS='=' read -r name version; do
        wanted[$name]=$version
    done < "$repo/config/live-dependencies.txt"
    while read -r input hash; do
        key=${input%%=*}
        version=${input#*=}
        [[ $key =~ ^[a-z0-9][a-z0-9+.-]*:(amd64|i386|all)$ && $version != "$input" &&
           -n $version && $hash =~ ^[0-9a-f]{64}$ && ! -v wanted[$key] &&
           ! -v wanted[${key%:*}] ]] || die "Invalid or duplicate Steam runtime entry: $input"
        wanted[$key]=$version
        locked_hash[$key]=$hash
    done < "$repo/config/live/steam-runtime.txt"
    for name in branding bridge desktop desktop-widgets gaming hub plasma-theme translations wallpapers; do
        wanted[fluffyos-$name]=local
    done
    installer_version=$(python3 -c 'import json, sys; print(json.load(open(sys.argv[1]))["imagePatches"]["calamares"])' \
        "$repo/config/base-manifest.json")
    for name in calamares calamares-data libcalamares3.3 libcalamaresui3.3; do
        wanted[$name]=$installer_version
    done
    version=$(python3 -c 'import json, sys; print(json.load(open(sys.argv[1]))["imagePatches"]["calamares-settings-ubuntu"])' \
        "$repo/config/base-manifest.json")
    for name in calamares-settings-ubuntu-common calamares-settings-ubuntu-common-data; do
        wanted[$name]=$version
    done
    chooser_version=$(python3 -c 'import json, sys; print(json.load(open(sys.argv[1]))["imagePackages"]["kubuntu-installer-prompt"])' \
        "$repo/config/base-manifest.json")
    wanted[kubuntu-installer-prompt]=$chooser_version+fluffyos1
    wanted[plasma-welcome]=$(python3 -c 'import json, sys; print(json.load(open(sys.argv[1]))["imagePatches"]["plasma-welcome"])' \
        "$repo/config/base-manifest.json")
    workspace_version=$(python3 -c 'import json, sys; print(json.load(open(sys.argv[1]))["imagePatches"]["plasma-workspace"])' \
        "$repo/config/base-manifest.json")
    while IFS= read -r name; do
        wanted[$name]=$workspace_version
    done < "$repo/config/live/plasma-workspace-runtime.txt"
    software_properties_version=$(python3 -c 'import json, sys; print(json.load(open(sys.argv[1]))["imagePatches"]["software-properties"])' \
        "$repo/config/base-manifest.json")
    while IFS= read -r name; do
        wanted[$name]=$software_properties_version
    done < "$repo/config/live/software-properties-runtime.txt"
    shopt -s nullglob
    debs=("$packages"/*.deb)
    [[ ${#debs[@]} == "${#wanted[@]}" ]] || die "Expected exactly ${#wanted[@]} .deb inputs"
    for file in "${debs[@]}"; do
        name=$(dpkg-deb -f "$file" Package)
        version=$(dpkg-deb -f "$file" Version)
        arch=$(dpkg-deb -f "$file" Architecture)
        [[ $arch == amd64 || $arch == all || $arch == i386 ]] || die "Wrong package architecture: $file"
        key=$name:$arch
        input=$key
        if [[ ! -v wanted[$input] && ( $arch == amd64 || $arch == all ) ]]; then
            input=$name
        fi
        [[ -v wanted[$input] && ! -v seen[$key] ]] || die "Unexpected or duplicate input: $key"
        if [[ ${wanted[$input]} == local ]]; then
            package_version=${package_version:-$version}
            [[ $version == "$package_version" ]] || die "All FluffyOS packages must have the same version"
        else
            [[ $version == "${wanted[$input]}" ]] || die "Unexpected version for $key: $version"
        fi
        if [[ -v locked_hash[$key] ]]; then
            actual=$(sha256sum < "$file")
            [[ ${actual%% *} == "${locked_hash[$key]}" ]] || die "Steam runtime checksum does not match: $key"
        fi
        seen[$key]=$version
        unset 'wanted[$input]'
        install_paths+=("/tmp/fluffyos-packages/${file##*/}")
    done

    stage=$(mktemp -d -- "$(dirname -- "$output")/.fluffy-live.XXXXXXXX")
    cleanup() {
        local result=$? index
        trap - EXIT
        for ((index=${#mounted[@]}-1; index>=0; index--)); do
            if ! umount -- "${mounted[index]}"; then
                printf 'Could not unmount %s. Staging preserved at %s\n' "${mounted[index]}" "$stage" >&2
                exit 1
            fi
        done
        rm -rf -- "$stage"
        exit "$result"
    }
    trap cleanup EXIT
    trap 'exit 130' INT
    trap 'exit 143' TERM
    iso=$stage/iso
    squash=$stage/squash
    root=$stage/root
    mkdir -- "$iso" "$squash" "$root" "$stage/upper" "$stage/overlay-work"
    mount -o loop,ro -- "$base" "$iso"
    mounted+=("$iso")
    mount -t squashfs -o loop,ro -- "$iso/casper/filesystem.squashfs" "$squash"
    mounted+=("$squash")
    mount -t overlay overlay \
        -o "lowerdir=$squash,upperdir=$stage/upper,workdir=$stage/overlay-work" "$root"
    mounted+=("$root")

    printf 'Installing FluffyOS %s in the live filesystem\n' "$package_version"
    mkdir -- "$root/tmp/fluffyos-packages"
    mount --bind "$packages" "$root/tmp/fluffyos-packages"
    mounted+=("$root/tmp/fluffyos-packages")
    mount -o remount,bind,ro "$root/tmp/fluffyos-packages"
    mount -t proc proc "$root/proc"
    mounted+=("$root/proc")

    local -a guest=(chroot "$root" /usr/bin/env -i HOME=/root PATH=/usr/sbin:/usr/bin:/sbin:/bin
        LANG=C.UTF-8 DEBIAN_FRONTEND=noninteractive)
    path=$root/usr/sbin/policy-rc.d
    [[ ! -e $path && ! -L $path ]] || die "Base already provides a service-start policy"
    printf '#!/bin/sh\nexit 101\n' > "$path"
    chmod 0755 -- "$path"
    "${guest[@]}" dpkg --add-architecture i386
    mkdir -- "$root/tmp/fluffyos-apt"
    touch -- "$root/tmp/fluffyos-apt/sources.list"
    local -a apt_offline=(-o Dir::Etc::sourcelist=/tmp/fluffyos-apt/sources.list
        -o Dir::Etc::sourceparts=/tmp/fluffyos-apt)
    "${guest[@]}" apt-get "${apt_offline[@]}" --yes --no-remove --no-install-recommends \
        -o Dpkg::Options::=--force-confold install "${install_paths[@]}"
    "${guest[@]}" apt-get "${apt_offline[@]}" check
    rm -- "$root/tmp/fluffyos-apt/sources.list"
    rmdir -- "$root/tmp/fluffyos-apt"
    audit=$("${guest[@]}" dpkg --audit)
    [[ -z $audit ]] || die "$audit"
    for key in "${!seen[@]}"; do
        identity=$("${guest[@]}" dpkg-query -W -f='${db:Status-Status}=${Version}' "$key")
        [[ $identity == "installed=${seen[$key]}" ]] || die "Wrong installed package state: $key $identity"
    done
    "${guest[@]}" dpkg-query -W -f='${db:Status-Status}\t${Package}\t${Architecture}\t${Version}\n' |
        awk -F '\t' '$1=="installed" {print $2 ($3=="i386" ? ":i386" : "") " " $4}' |
        sort > "$stage/filesystem.manifest"

    rm -- "$path"
    umount -- "$root/proc"
    umount -- "$root/tmp/fluffyos-packages"
    unset 'mounted[4]' 'mounted[3]'
    rmdir -- "$root/tmp/fluffyos-packages"
    # The dbus package trigger can generate an ID inside the chroot.
    [[ -f $squash/etc/machine-id && ! -s $squash/etc/machine-id &&
       ! -e $squash/var/lib/dbus/machine-id ]] || die "Unexpected machine ID in the base image"
    if [[ -s $root/etc/machine-id ]]; then
        cp -p -- "$squash/etc/machine-id" "$root/etc/machine-id"
    fi
    rm -f -- "$root/var/lib/dbus/machine-id"
    if [[ -d $root/root/.ssh ]]; then
        [[ -z $(find "$root/root/.ssh" -mindepth 1 -print -quit) ]] ||
            die "Live filesystem contains root SSH material"
    fi
    awk -F: '$3 >= 1000 && $3 < 60000 {exit 1}' "$root/etc/passwd" ||
        die "Live filesystem contains a regular user account"

    local branding=$root/etc/calamares/branding/fluffyos
    grep -qx 'branding: kubuntu' "$root/etc/calamares/settings.conf" ||
        die "Unexpected Calamares settings in the base image"
    mkdir -- "$branding"
    install -m 0644 -- "$repo/config/live/calamares-branding.desc" "$branding/branding.desc"
    install -m 0644 -- "$repo/config/live/slideshow.qml" "$branding/slideshow.qml"
    install -D -m 0644 -- "$root/usr/share/calamares/fluffyos/calamares-fluffyos_de.qm" \
        "$branding/lang/calamares-fluffyos_de.qm"
    install -m 0644 -- "$root/usr/share/plasma/plasmoids/org.fluffyos.identity/contents/images/FluffyOS.png" \
        "$branding/logo.png"
    install -m 0644 -- "$root/usr/share/pixmaps/org.fluffyos.Hub.png" "$branding/icon.png"
    sed -i 's/^branding: kubuntu$/branding: fluffyos/' "$root/etc/calamares/settings.conf"

    path=$root/etc/calamares/modules/bootloader.conf
    [[ -f $path && ! -L $path ]] || die "Missing Calamares bootloader configuration in the base image"
    if grep -Eq '^[[:space:]]*installEFIFallback[[:space:]]*:' "$path"; then
        die "Unexpected Calamares EFI fallback setting in the base image"
    fi
    # Ubuntu grub-install writes a signed shim fallback. Calamares would replace it with GRUB.
    printf '\ninstallEFIFallback: false\n' >> "$path"

    path=$root/etc/calamares/modules/partition.conf
    [[ -f $path && ! -L $path ]] || die "Missing Calamares partition configuration in the base image"
    grep -Fxq 'defaultFileSystemType: "ext4"' "$path" &&
        [[ $(grep -c '^availableFileSystemTypes:' "$path") == 1 ]] &&
        grep -Fxq 'availableFileSystemTypes: ["ext4","btrfs","xfs"]' "$path" ||
        die "Unexpected Calamares guided filesystem choices in the base image"
    sed -i 's/^availableFileSystemTypes: .*/availableFileSystemTypes: ["ext4"]/' "$path"

    path=$root/etc/calamares/modules/packages.conf
    grep -Fxq '      - libcalamaresui3.3' "$path" ||
        die "Unexpected Calamares removal list in the base image"
    sed -i '/^      - libcalamaresui3\.3$/a\      - libcalamares3.3' "$path"

    path=$root/etc/xdg/kdeglobals
    [[ ! -e $path && ! -L $path ]] || die "Base already ships a system kdeglobals"
    install -m 0644 -- "$root/usr/share/color-schemes/FluffyNeon.colors" "$path"
    printf '\n[KDE]\nLookAndFeelPackage=org.fluffyos.neon\n' >> "$path"
    install -D -m 0644 -- "$path" "$root/var/lib/fluffyos/image-kdeglobals"

    bash "$repo/tools/install-live-login-branding.sh" "$root"

    bash "$repo/tools/brand-live-plymouth.sh" "$root" "$iso/casper/initrd" "$stage/initrd"

    path=$root/usr/share/applications/kubuntu-calamares.desktop
    grep -Fxq 'Name=Install Kubuntu 26.04' "$path" || die "Unexpected live installer shortcut"
    sed -i -e '/^Name\(\[[^]]*\]\)\?=/s/Kubuntu 26\.04/FluffyOS/g' \
        -e '/^GenericName\(\[[^]]*\]\)\?=/s/Kubuntu/FluffyOS/g' "$path"

    printf 'Compressing the live filesystem\n'
    mksquashfs "$root" "$stage/filesystem.squashfs" -noappend -comp zstd -Xcompression-level 8 \
        -b 131072 -processors 4 -mem 2G -no-progress
    grep -Fq 'Try or Install Kubuntu' "$iso/boot/grub/grub.cfg"
    grep -Fq 'Kubuntu (safe graphics)' "$iso/boot/grub/grub.cfg"
    sed -e 's/Try or Install Kubuntu/Try or Install FluffyOS/' \
        -e 's/Kubuntu (safe graphics)/FluffyOS (safe graphics)/' \
        -e '/^[[:space:]]*grub_platform[[:space:]]*$/d' \
        "$iso/boot/grub/grub.cfg" > "$stage/grub.cfg"
    sed -E '/  \.\/(casper\/filesystem\.squashfs|casper\/initrd|boot\/grub\/grub\.cfg)$/d' \
        "$iso/md5sum.txt" > "$stage/md5sum.txt"
    for path in casper/filesystem.squashfs casper/filesystem.manifest casper/initrd boot/grub/grub.cfg; do
        hash=$(md5sum < "$stage/${path##*/}")
        printf '%s  ./%s\n' "${hash%% *}" "$path" >> "$stage/md5sum.txt"
    done

    printf 'Replaying the base ISO boot configuration\n'
    xorriso -indev "$base" -outdev "$stage/live.iso" -overwrite on \
        -map "$stage/filesystem.squashfs" /casper/filesystem.squashfs \
        -map "$stage/filesystem.manifest" /casper/filesystem.manifest \
        -map "$stage/initrd" /casper/initrd \
        -map "$stage/grub.cfg" /boot/grub/grub.cfg -map "$stage/md5sum.txt" /md5sum.txt \
        -boot_image any replay -commit -end
    xorriso -indev "$stage/live.iso" -report_el_torito plain > "$stage/boot-report.txt"
    grep -Eq 'El Torito boot img.*BIOS' "$stage/boot-report.txt"
    grep -Eq 'El Torito boot img.*UEFI' "$stage/boot-report.txt"
    hash=$(sha256sum < "$stage/live.iso")
    printf '%s  %s\n' "${hash%% *}" "${output##*/}" > "$stage/live.sha256"
    (
        printf 'Base SHA256: %s\nFluffyOS package version: %s\n' "$expected" "$package_version"
        xorriso -version
        mksquashfs -version
        printf '\nPackage SHA256:\n'
        cd -- "$packages"
        sha256sum -- ./*.deb
    ) > "$stage/live.inputs.txt"
    chmod 0644 -- "$stage/live.iso" "$stage/live.sha256" "$stage/live.inputs.txt"
    mv -n -- "$stage/live.iso" "$output"
    mv -n -- "$stage/live.sha256" "$output.sha256"
    mv -n -- "$stage/live.inputs.txt" "$output.inputs.txt"
    [[ ! -e $stage/live.iso && ! -e $stage/live.sha256 && ! -e $stage/live.inputs.txt ]] ||
        die "Destination was created by another process during the build"
    printf 'Built %s\n' "$output"
    exit 0
}

# Keep all mounts private and prevent package scripts from reaching the network.
if [[ ${FLUFFYOS_IMAGE_NAMESPACE:-} != 1 ]]; then
    shell_options=()
    [[ $- != *x* ]] || shell_options=(-x)
    exec unshare --mount --net --propagation private -- \
        env FLUFFYOS_IMAGE_NAMESPACE=1 bash "${shell_options[@]}" "$0" "$@"
fi
# The EXIT trap can run after Bash has unwound build_image's local variables.
declare -a mounted=()
stage=''
build_image "$@"
