#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C.UTF-8

if [[ $# != 2 || $EUID == 0 ]]; then
    printf '%s\n' 'Usage as a regular user: build-live-chooser.sh KUBUNTU_INSTALLER_PROMPT.dsc PACKAGE_DIR' >&2
    exit 1
fi

repo=$(cd -- "$(dirname -- "$0")/.." && pwd)
dsc=$(realpath -e -- "$1")
output=$(realpath -e -- "$2")
expected=f9f6a2ca622e1af4ead815a3f4ba311caf82335b41c3412f422d7f17a4b29a85
actual=$(sha256sum < "$dsc")
if [[ ${actual%% *} != "$expected" ]]; then
    printf '%s\n' 'Kubuntu live chooser source descriptor checksum does not match the Kubuntu base' >&2
    exit 1
fi

stage=$(mktemp -d -- "$output/.fluffy-chooser.XXXXXXXX")
trap 'rm -rf -- "$stage"' EXIT
dpkg-source -x "$dsc" "$stage/source"
cd -- "$stage/source"

patch --fuzz=0 -p1 < "$repo/config/live/live-chooser-branding.patch"
sed -i 's/Kubuntu/FluffyOS/g' src/translations/*.ts
version=$(dpkg-parsechangelog --show-field Version)+fluffyos1
{
    printf 'kubuntu-installer-prompt (%s) resolute; urgency=medium\n\n' "$version"
    printf '  * Apply FluffyOS branding to the live chooser.\n\n'
    printf ' -- FluffyOS Build <build@fluffyos.invalid>  %s\n\n' "$(date -R)"
    cat debian/changelog
} > debian/changelog.fluffy
mv -- debian/changelog.fluffy debian/changelog

dpkg-buildpackage -b -us -uc -j4
cd -- "$stage"
package=kubuntu-installer-prompt_${version}_$(dpkg --print-architecture).deb
if [[ -e $output/$package || -L $output/$package ]]; then
    printf 'Expected a new destination for %s\n' "$package" >&2
    exit 1
fi
cp -- "$package" "$output/$package"
printf 'Built %s\n' "$output/$package"
