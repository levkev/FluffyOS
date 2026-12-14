#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
stage=$root/tools/stage-apt-repository.sh
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
cd "$work"
export GNUPGHOME=$work/keys
mkdir -m 700 "$GNUPGHOME"
gpg --batch --passphrase '' --quick-generate-key 'Staging test <test@example.invalid>' ed25519 sign 1d
key=$(gpg --with-colons --list-keys | awk -F: '$1 == "fpr" {print $10; exit}')

build() {
    mkdir -p "$1" fixture/DEBIAN
    for component in branding bridge desktop desktop-widgets gaming hub plasma-theme translations wallpapers; do
        case $component in
            bridge|desktop-widgets|gaming|hub) arch=amd64 ;;
            *) arch=all ;;
        esac
        cat >fixture/DEBIAN/control <<EOF
Package: fluffyos-$component
Version: $2
Architecture: $arch
Maintainer: Test <test@example.invalid>
Description: Staging fixture
EOF
        dpkg-deb --build --root-owner-group fixture "$1/fluffyos-$component.deb" >/dev/null
    done
}

reject() {
    if bash "$stage" "$1" rejected "$key" "$2" >error.log 2>&1; then
        echo "Unexpected success for $1 against $2" >&2
        exit 1
    fi
    grep -F -- "$3" error.log || { cat error.log >&2; exit 1; }
    test ! -e rejected
}

build first '1.0~dev9'
build second '1.0~dev10'
bash "$stage" first initial "$key"
bash "$stage" first refresh "$key" initial
bash "$stage" second upgrade "$key" initial
gpg --verify upgrade/dists/resolute/InRelease
reject first upgrade 'must be greater'
sed -i 's/^Version:.*/Version: 1.0~dev9/' fixture/DEBIAN/control
echo changed >fixture/data
dpkg-deb --build --root-owner-group fixture first/fluffyos-wallpapers.deb >/dev/null
reject first initial 'fluffyos-wallpapers changed without a version bump'
index=initial/dists/resolute/main/binary-amd64/Packages
sed -i 's/^Package: fluffyos-hub$/Package: fluffyos-unexpected/' "$index"
reject second initial 'Package names or architectures differ'
sed -i '1,/^$/d' "$index"
reject second initial 'Expected nine packages'
