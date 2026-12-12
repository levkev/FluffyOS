#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C.UTF-8

if [[ $# != 2 || $EUID == 0 ]]; then
    printf 'Usage as a regular user: %s PLASMA_WORKSPACE.dsc PACKAGE_DIR\n' "$0" >&2
    exit 1
fi

repo=$(cd -- "$(dirname -- "$0")/.." && pwd)
dsc=$(realpath -e -- "$1")
output=$(realpath -e -- "$2")
expected=e4f67a33f3f34c7db92408a61d638c60660496717196d23bd87547f1b67edd06
actual=$(sha256sum < "$dsc")
if [[ ${actual%% *} != "$expected" ]]; then
    printf '%s\n' 'Plasma Workspace source descriptor checksum does not match the pinned Kubuntu package' >&2
    exit 1
fi

stage=$(mktemp -d -- "$output/.fluffy-plasma-workspace.XXXXXXXX")
trap 'rm -rf -- "$stage"' EXIT
dpkg-source -x "$dsc" "$stage/source"
cd -- "$stage/source"

patch --fuzz=0 -p1 < "$repo/config/live/plasma-grid-resize-origin.patch"
patch --fuzz=0 -p1 < "$repo/config/live/plasma-image-wallpaper-startup.patch"
version=$(dpkg-parsechangelog --show-field Version)+fluffyos2
{
    printf 'plasma-workspace (%s) resolute; urgency=medium\n\n' "$version"
    printf '  * Preserve the original work area during Plasma display changes.\n'
    printf '  * Let the desktop start while the image wallpaper loads.\n\n'
    printf ' -- FluffyOS Build <build@fluffyos.invalid>  %s\n\n' "$(date -R)"
    cat debian/changelog
} > debian/changelog.fluffy
mv -- debian/changelog.fluffy debian/changelog

DEB_BUILD_OPTIONS="${DEB_BUILD_OPTIONS:+$DEB_BUILD_OPTIONS }noddebs" dpkg-buildpackage -b -us -uc -j4
cd -- "$stage"
arch=$(dpkg --print-architecture)
files=()
while IFS= read -r name; do
    file=${name}_${version#*:}_${arch}.deb
    if [[ $name == plasma-workspace-data ]]; then
        file=${name}_${version#*:}_all.deb
    fi
    if [[ ! -f $file || -e $output/$file || -L $output/$file ]]; then
        printf 'Expected a built package and a new destination for %s\n' "$file" >&2
        exit 1
    fi
    files+=("$file")
done < "$repo/config/live/plasma-workspace-runtime.txt"
cp -- "${files[@]}" "$output/"
printf 'Built %s\n' "${files[@]}"
