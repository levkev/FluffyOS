#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C.UTF-8

if [[ $# != 2 || $EUID == 0 ]]; then
    printf '%s\n' 'Usage as a regular user: build-live-installer.sh CALAMARES.dsc PACKAGE_DIR' >&2
    exit 1
fi

repo=$(cd -- "$(dirname -- "$0")/.." && pwd)
dsc=$(realpath -e -- "$1")
output=$(realpath -e -- "$2")
expected=eea639fe743e504ad5ff23659ceccb8f1966cb624e672cef4f04640eeabe11d7
actual=$(sha256sum < "$dsc")
if [[ ${actual%% *} != "$expected" ]]; then
    printf '%s\n' 'Calamares source descriptor checksum does not match the Kubuntu base' >&2
    exit 1
fi

stage=$(mktemp -d -- "$output/.fluffy-installer.XXXXXXXX")
trap 'rm -rf -- "$stage"' EXIT
dpkg-source -x "$dsc" "$stage/source"

cd -- "$stage/source"
base_version=$(dpkg-parsechangelog --show-field Version)
version=$base_version+fluffyos6
for patch in partition-label-palette.patch compact-installer.patch installer-sidebar-utilities.patch compact-installer-navigation.patch; do
    install -m 0644 -- "$repo/config/live/$patch" "debian/patches/$patch"
    printf '\n%s\n' "$patch" >> debian/patches/series
done
{
    printf 'calamares (%s) resolute; urgency=medium\n\n' "$version"
    printf '  * Draw partition legend text with the widget palette.\n'
    printf '  * Keep navigation visible and make large pages scroll on compact displays.\n'
    printf '  * Give translated sidebar utilities room for their labels.\n'
    printf '  * Keep compact pages from expanding the installer past its navigation.\n'
    printf '  * Fit translated step and utility labels in the compact sidebar.\n'
    printf '  * Keep pages scrollable when the display changes during installation.\n\n'
    printf ' -- FluffyOS Build <build@fluffyos.invalid>  %s\n\n' "$(date -R)"
    cat debian/changelog
} > debian/changelog.fluffy
mv -- debian/changelog.fluffy debian/changelog

dpkg-buildpackage -b -us -uc -j4
cd -- "$stage"
arch=$(dpkg --print-architecture)
packages=(
    "calamares_${version}_${arch}.deb"
    "calamares-data_${version}_all.deb"
    "libcalamares3.3_${version}_${arch}.deb"
    "libcalamaresui3.3_${version}_${arch}.deb"
)
for package in "${packages[@]}"; do
    if [[ ! -f $package || -e $output/$package || -L $output/$package ]]; then
        printf 'Expected a built package and a new destination for %s\n' "$package" >&2
        exit 1
    fi
done
cp -- "${packages[@]}" "$output/"
printf 'Built %s\n' "${packages[@]}"
