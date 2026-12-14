#!/usr/bin/env bash
set -euo pipefail

work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
mkdir -p "$work"/{tools,config,"release review"/{dev67,dev67-extra}}
cp "$(dirname -- "$0")/../tools/verify-dev67-handoff.sh" "$work/tools/"
cd "$work/release review"
printf 'image\n' > dev67/image
printf 'log\n' > dev67-extra/report
(cd dev67 && sha256sum image > handoff.sha256)
(cd dev67-extra && sha256sum -b report > SHA256SUMS)
sha256sum -t dev67/handoff.sha256 dev67-extra/SHA256SUMS > ../config/dev67-evidence.sha256
verify() {
    bash ../tools/verify-dev67-handoff.sh "$PWD"
}
reject() {
    if verify > ../result 2>&1; then
        echo "Unexpected verification success for $1" >&2
        exit 1
    fi
    grep -F -- "$1" ../result
}
verify
mv dev67/image dev67/saved
reject image
mv dev67/saved dev67/image
printf 'changed\n' > dev67-extra/report
reject report
(cd dev67-extra && sha256sum -b report > SHA256SUMS)
reject dev67-extra/SHA256SUMS
