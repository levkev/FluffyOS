#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C.UTF-8

if [[ $# != 2 || $EUID == 0 ]]; then
    printf 'Usage as a regular user: %s PLASMA_WELCOME.dsc PACKAGE_DIR\n' "$0" >&2
    exit 1
fi

repo=$(cd -- "$(dirname -- "$0")/.." && pwd)
dsc=$(realpath -e -- "$1")
output=$(realpath -e -- "$2")
expected=61fbdf99f9bb650877b108cabfc47476055bbe5707706d188993209811e4471c
actual=$(sha256sum < "$dsc")
if [[ ${actual%% *} != "$expected" ]]; then
    printf '%s\n' 'Plasma Welcome source descriptor checksum does not match the pinned Kubuntu package' >&2
    exit 1
fi

stage=$(mktemp -d -- "$output/.fluffy-welcome.XXXXXXXX")
trap 'rm -rf -- "$stage"' EXIT
dpkg-source -x "$dsc" "$stage/source"
cd -- "$stage/source"

patch --fuzz=0 -p1 < "$repo/config/live/welcome-network-settings.patch"
version=$(dpkg-parsechangelog --show-field Version)+fluffyos1
{
    printf 'plasma-welcome (%s) resolute; urgency=medium\n\n' "$version"
    printf '  * Open native Network Settings from the network page.\n\n'
    printf ' -- FluffyOS Build <build@fluffyos.invalid>  %s\n\n' "$(date -R)"
    cat debian/changelog
} > debian/changelog.fluffy
mv -- debian/changelog.fluffy debian/changelog

dpkg-buildpackage -b -us -uc -j4
cd -- "$stage"
package=plasma-welcome_${version}_$(dpkg --print-architecture).deb
if [[ -e $output/$package || -L $output/$package ]]; then
    printf 'Expected a new destination for %s\n' "$package" >&2
    exit 1
fi
cp -- "$package" "$output/$package"
printf 'Built %s\n' "$output/$package"
