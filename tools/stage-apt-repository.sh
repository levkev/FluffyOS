#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C

[[ $# == 3 || $# == 4 ]] || { echo 'Usage: stage-apt-repository.sh PACKAGE_DIR OUTPUT_DIR SIGNER_FINGERPRINT [PREVIOUS_REPOSITORY]' >&2; exit 1; }
input=$(realpath -e -- "$1")
output=$(realpath -m -- "$2")
signer=$3
previous=
if [[ $# == 4 ]]; then
    previous=$(realpath -e -- "$4/dists/resolute/main/binary-amd64/Packages")
fi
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
    if [[ -n $previous ]]; then
        python3 - "$previous" "$index" <<'PY'
from pathlib import Path
import re
import subprocess
import sys


def packages(path):
    result = {}
    versions = set()
    for paragraph in Path(path).read_text(encoding="utf-8").strip().split("\n\n"):
        fields = {}
        for line in paragraph.splitlines():
            if line.startswith((" ", "\t")):
                continue
            name, sep, value = line.partition(":")
            if not sep or name in fields:
                raise SystemExit(f"Malformed package index: {path}")
            fields[name] = value.strip()
        key = (fields.get("Package"), fields.get("Architecture"))
        version = fields.get("Version", "")
        digest = fields.get("SHA256", "")
        if key in result or not version or not re.fullmatch("[0-9a-f]{64}", digest):
            raise SystemExit(f"Invalid or duplicate package entry in {path}: {key}")
        versions.add(version)
        result[key] = digest
    if len(versions) != 1 or len(result) != 9:
        raise SystemExit(f"Expected nine packages at one version in {path}")
    return versions.pop(), result


old, baseline = packages(sys.argv[1])
new, candidate = packages(sys.argv[2])
if baseline.keys() != candidate.keys():
    raise SystemExit("Package names or architectures differ from the previous repository")
if old == new:
    for key, digest in candidate.items():
        if digest != baseline[key]:
            raise SystemExit(f"{key[0]} changed without a version bump: {new}")
elif subprocess.run(["dpkg", "--compare-versions", new, "gt", old]).returncode != 0:
    raise SystemExit(f"New package version {new} must be greater than {old}")
PY
    fi
    gzip -n -k "$index"
    apt-ftparchive \
        -o APT::FTPArchive::Release::Origin=FluffyOS \
        -o APT::FTPArchive::Release::Label=FluffyOS \
        -o APT::FTPArchive::Release::Suite=resolute \
        -o APT::FTPArchive::Release::Codename=resolute \
        -o APT::FTPArchive::Release::Architectures=amd64 \
        -o APT::FTPArchive::Release::Components=main \
        -o "APT::FTPArchive::Release::Valid-Until=$(date -u -R -d '+14 days')" \
        release dists/resolute > Release
    mv -- Release dists/resolute/
    gpg --local-user "$signer" --armor --output dists/resolute/InRelease --clearsign dists/resolute/Release
    gpg --local-user "$signer" --armor --output dists/resolute/Release.gpg --detach-sign dists/resolute/Release
)
mv -T --no-clobber -- "$stage" "$output"
[[ ! -e $stage ]] || { echo 'The repository output already exists' >&2; exit 1; }
printf 'Staged FluffyOS %s at %s\n' "$version" "$output"
