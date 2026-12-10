#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C

[[ $# == 2 ]] || { echo 'Usage: collect-image-inventory.sh IMAGE.iso OUTPUT_DIR' >&2; exit 1; }
[[ $EUID == 0 ]] || { echo 'Use sudo to mount the image read-only' >&2; exit 1; }
image=$(realpath -e -- "$1")
output=$(realpath -m -- "$2")
[[ -f $image && ! -e $output && ! -L $output ]] ||
    { echo 'Provide an ISO and a fresh output directory' >&2; exit 1; }

umask 022
stage=$(mktemp -d -- "$(dirname -- "$output")/.fluffy-inventory.XXXXXXXX")
finish() {
    if mountpoint -q -- "$stage/root"; then umount -- "$stage/root" || return; fi
    if mountpoint -q -- "$stage/media"; then umount -- "$stage/media" || return; fi
    rm -rf -- "$stage"
}
trap finish EXIT
mkdir -- "$stage/media" "$stage/root" "$stage/report"
mount -o loop,ro -- "$image" "$stage/media"
mount -t squashfs -o loop,ro -- "$stage/media/casper/filesystem.squashfs" "$stage/root"

report=$stage/report
cp -- "$stage/media/casper/filesystem.manifest" "$report/filesystem.manifest"
image_hash=$(sha256sum < "$image")
printf '%s  %s\n' "${image_hash%% *}" "$(basename -- "$image")" > "$report/image.sha256"
printf 'package\tarchitecture\tversion\tsource\tsource_version\tcopyright_path\n' > "$report/packages.tsv"
dpkg-query --admindir="$stage/root/var/lib/dpkg" -W \
    -f='${db:Status-Status}\t${binary:Package}\t${Architecture}\t${Version}\t${source:Package}\t${source:Version}\n' |
    while IFS=$'\t' read -r state package arch version source source_version; do
        [[ $state == installed ]] || continue
        notice=/usr/share/doc/${package%:*}/copyright
        resolved=$(realpath -e -- "$stage/root$notice" 2>/dev/null || true)
        [[ $resolved == "$stage/root/"* && -f $resolved && -s $resolved ]] || notice=
        printf '%s\t%s\t%s\t%s\t%s\t%s\n' "$package" "$arch" "$version" "$source" "$source_version" "$notice"
    done | sort >> "$report/packages.tsv"
python3 "$(dirname -- "$0")/collect-image-licenses.py" "$stage/root" "$report"

printf 'payload\tsha256\n' > "$report/snaps.tsv"
for directory in "$stage/root/var/lib/snapd" "$stage/media"; do
    [[ -d $directory ]] || continue
    find "$directory" -type f -name '*.snap' -print0 | sort -z |
        while IFS= read -r -d '' snap; do
            hash=$(sha256sum < "$snap")
            printf '%s\t%s\n' "${snap#"$stage"/}" "${hash%% *}"
        done >> "$report/snaps.tsv"
done

chmod 0755 "$report"
mv -T --no-clobber -- "$report" "$output"
[[ ! -e $report ]] || { echo 'The inventory output already exists' >&2; exit 1; }
