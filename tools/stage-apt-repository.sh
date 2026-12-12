#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C

[[ $# == 3 ]] || { echo 'Usage: stage-fluffy-apt.sh PACKAGE_DIR OUTPUT_DIR SIGNER_FINGERPRINT' >&2; exit 1; }
input=$(realpath -e -- "$1")
output=$(realpath -m -- "$2")
signer=$3
[[ -d $input && ! -e $output && ! -L $output && $signer =~ ^[[:xdigit:]]{40}$ ]] ||
    { echo 'Provide a package directory, a fresh output directory and a full signer fingerprint' >&2; exit 1; }
umask 022
stage=$(mktemp -d -- "$(dirname -- "$output")/.fluffy-apt.XXXXXXXX")
trap 'rm -rf -- "$stage"' EXIT
chmod 0755 "$stage"
mkdir -p -- "$stage/pool/main/f/fluffyos" "$stage/dists/resolute/main/binary-amd64"
declare -A required=( [branding]=all [bridge]=amd64 [desktop]=all [desktop-widgets]=amd64
    [gaming]=amd64 [hub]=amd64 [plasma-theme]=all [translations]=all [wallpapers]=all )
version=
shopt -s nullglob
for deb in "$input"/fluffyos-*.deb; do
    package=$(dpkg-deb -f "$deb" Package)
    arch=$(dpkg-deb -f "$deb" Architecture)
    candidate_version=$(dpkg-deb -f "$deb" Version)
    component=${package#fluffyos-}
    [[ $package == fluffyos-* && ${required[$component]:-} == "$arch" ]] ||
        { printf 'Unexpected package or architecture: %s %s\n' "$package" "$arch" >&2; exit 1; }
    version=${version:-$candidate_version}
    [[ $version == "$candidate_version" ]] ||
        { printf 'Package versions must match: %s\n' "$package" >&2; exit 1; }
    unset 'required[$component]'
    install -m 0644 -- "$deb" "$stage/pool/main/f/fluffyos/${package}_${version}_${arch}.deb"
done
[[ -z ${required[*]-} ]] || { echo 'Missing FluffyOS packages' >&2; exit 1; }

(
    cd -- "$stage"
    index=dists/resolute/main/binary-amd64/Packages
    apt-ftparchive packages pool > "$index"
    gzip -n -k "$index"
    lifetime=$((14 * 24 * 60 * 60))
    apt-ftparchive \
        -o APT::FTPArchive::Release::Origin=FluffyOS \
        -o APT::FTPArchive::Release::Label=FluffyOS \
        -o APT::FTPArchive::Release::Suite=resolute \
        -o APT::FTPArchive::Release::Codename=resolute \
        -o APT::FTPArchive::Release::Architectures=amd64 \
        -o APT::FTPArchive::Release::Components=main \
        -o "APT::FTPArchive::Release::ValidTime=$lifetime" \
        release dists/resolute > Release
    # apt-ftparchive can silently ignore an unsupported expiry option.
    issued=$(sed -n 's/^Date: //p' Release)
    expires=$(sed -n 's/^Valid-Until: //p' Release)
    if [[ -z $issued || -z $expires ]] ||
        ! start=$(date -u -d "$issued" +%s) || ! end=$(date -u -d "$expires" +%s) ||
        (( end - start != lifetime )); then
        echo 'Refusing to sign Release without a 14-day validity window' >&2
        exit 1
    fi
    mv -- Release dists/resolute/
    gpg --local-user "$signer" --armor --output dists/resolute/InRelease --clearsign dists/resolute/Release
    gpg --local-user "$signer" --armor --output dists/resolute/Release.gpg --detach-sign dists/resolute/Release
)
mv -T --no-clobber -- "$stage" "$output"
[[ ! -e $stage ]] || { echo 'The repository output already exists' >&2; exit 1; }
printf 'Staged FluffyOS %s at %s\n' "$version" "$output"
