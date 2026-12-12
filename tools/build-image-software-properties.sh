#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C.UTF-8

if [[ $# != 2 || $EUID == 0 ]]; then
    printf 'Usage as a regular user: %s SOFTWARE_PROPERTIES.dsc PACKAGE_DIR\n' "$0" >&2
    exit 1
fi

repo=$(cd -- "$(dirname -- "$0")/.." && pwd)
dsc=$(realpath -e -- "$1")
output=$(realpath -e -- "$2")
expected=5f7475eed73759a30a8380b2e40b9f26fa42b58fc0dafa01c3ec2d258d7c234c
actual=$(sha256sum < "$dsc")
if [[ ${actual%% *} != "$expected" ]]; then
    printf '%s\n' 'Software Properties source descriptor checksum does not match the pinned Ubuntu package' >&2
    exit 1
fi

stage=$(mktemp -d -- "$output/.fluffy-software-properties.XXXXXXXX")
trap 'rm -rf -- "$stage"' EXIT
dpkg-source -x "$dsc" "$stage/source"
cd -- "$stage/source"
patch --fuzz=0 -p1 < "$repo/config/live/software-properties-qt-apt-policy.patch"
patch --fuzz=0 -p1 < "$repo/config/live/software-properties-qt-driver-exit.patch"
version=$(dpkg-parsechangelog --show-field Version)+fluffyos2
{
    printf 'software-properties (%s) resolute; urgency=medium\n\n' "$version"
    printf '  * Wait for the Qt driver detection thread before destroying the UI.\n\n'
    printf ' -- FluffyOS Build <build@fluffyos.invalid>  %s\n\n' "$(date -R)"
    cat debian/changelog
} > debian/changelog.fluffy
mv -- debian/changelog.fluffy debian/changelog

dpkg-buildpackage -b -us -uc -j4
cd -- "$stage"
files=()
while IFS= read -r name; do
    file=${name}_${version}_all.deb
    if [[ ! -f $file || -e $output/$file || -L $output/$file ]]; then
        printf 'Expected a built package and a new destination for %s\n' "$file" >&2
        exit 1
    fi
    files+=("$file")
done < "$repo/config/live/software-properties-runtime.txt"
cp -- "${files[@]}" "$output/"
printf 'Built %s\n' "${files[@]}"
