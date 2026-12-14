#!/usr/bin/env bash
set -euo pipefail

if [[ $# != 1 ]]; then
    echo "Usage: bash tools/verify-dev67-handoff.sh RELEASE_REVIEW_DIRECTORY" >&2
    exit 1
fi
pins=$(realpath -e -- "$(dirname -- "$0")/../config/dev67-evidence.sha256")
cd -- "$1"

# Check every manifest against the checkout before following its relative paths.
sha256sum --strict --quiet -c "$pins"
while read -r digest manifest; do
    printf 'Checking %s\n' "$manifest"
    (
        cd -- "$(dirname -- "$manifest")"
        sha256sum --strict --quiet -c "$(basename -- "$manifest")"
    )
done < "$pins"
echo "All indexed dev67 files match."
