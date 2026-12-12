#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C.UTF-8

if [[ $# != 2 || $EUID == 0 ]]; then
    printf '%s\n' 'Usage as a regular user: build-live-settings.sh CALAMARES_SETTINGS_UBUNTU.dsc PACKAGE_DIR' >&2
    exit 1
fi

repo=$(cd -- "$(dirname -- "$0")/.." && pwd)
dsc=$(realpath -e -- "$1")
output=$(realpath -e -- "$2")
expected=76e02cb8aa87908e659da395ed71c1abecc4a02c462ba78b57002aec41e17d5e
actual=$(sha256sum < "$dsc")
if [[ ${actual%% *} != "$expected" ]]; then
    printf '%s\n' 'Calamares settings source descriptor checksum does not match the Kubuntu base' >&2
    exit 1
fi

stage=$(mktemp -d -- "$output/.fluffy-settings.XXXXXXXX")
trap 'rm -rf -- "$stage"' EXIT
dpkg-source -x "$dsc" "$stage/source"
cd -- "$stage/source"

patch --fuzz=0 -p1 < "$repo/config/live/installer-package-selection-locale.patch"
install -m 0644 -- "$repo/config/live/calamares-fluffyos_de.ts" common/modules/pkgselect/
version=$(dpkg-parsechangelog --show-field Version)+fluffyos1
{
    printf 'calamares-settings-ubuntu (%s) resolute; urgency=medium\n\n' "$version"
    printf '  * Translate the FluffyOS package selection page into German.\n\n'
    printf ' -- FluffyOS Build <build@fluffyos.invalid>  %s\n\n' "$(date -R)"
    cat debian/changelog
} > debian/changelog.fluffy
mv -- debian/changelog.fluffy debian/changelog

dpkg-buildpackage -b -us -uc -j4
cd -- "$stage"
file_version=${version#*:}
packages=(
    "calamares-settings-ubuntu-common_${file_version}_$(dpkg --print-architecture).deb"
    "calamares-settings-ubuntu-common-data_${file_version}_all.deb"
)
for package in "${packages[@]}"; do
    if [[ ! -f $package || -e $output/$package || -L $output/$package ]]; then
        printf 'Expected a built package and a new destination for %s\n' "$package" >&2
        exit 1
    fi
done
cp -- "${packages[@]}" "$output/"
printf 'Built %s\n' "${packages[@]}"
