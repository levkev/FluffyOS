#!/usr/bin/env bash
# Run in a disposable Kubuntu guest with the nine matching FluffyOS packages.
set -euo pipefail
export LC_ALL=C
[[ $# == 1 ]] || { echo "Usage: bash $0 PACKAGE_DIR" >&2; exit 2; }
helper=$(realpath -- "$(dirname -- "$0")/../tools/stage-apt-repository.sh")
work=$(mktemp -d)
export GNUPGHOME="$work/gnupg"
trap 'gpgconf --kill gpg-agent || :; rm -rf -- "$work"' EXIT
mkdir -m 700 "$GNUPGHOME"
gpg --batch --pinentry-mode loopback --passphrase '' --quick-gen-key \
    'FluffyOS expiry test <expiry@example.invalid>' ed25519 sign 1d
signer=$(gpg --batch --with-colons --list-keys | awk -F: '$1 == "fpr" {print $10}')
gpg --export "$signer" > "$work/public.gpg"
bash "$helper" "$1" "$work/repo" "$signer"
dist="$work/repo/dists/resolute"
gpgv --keyring "$work/public.gpg" --output "$work/clear" "$dist/InRelease"
cmp "$work/clear" "$dist/Release"
gpgv --keyring "$work/public.gpg" "$dist/Release.gpg" "$dist/Release"
start=$(date -u -d "$(sed -n 's/^Date: //p' "$work/clear")" +%s)
end=$(date -u -d "$(sed -n 's/^Valid-Until: //p' "$work/clear")" +%s)
(( end - start == 1209600 ))

# Simulate a generator ignoring ValidTime or emitting the wrong lifetime.
mkdir "$work/bin"
export GENERATOR
GENERATOR=$(command -v apt-ftparchive)
cat > "$work/bin/apt-ftparchive" <<'EOF'
#!/usr/bin/env bash
set -euo pipefail
if [[ $1 == packages ]]; then exec "$GENERATOR" "$@"; fi
"$GENERATOR" "$@" | sed "$FILTER"
EOF
cat > "$work/bin/gpg" <<'EOF'
#!/bin/sh
touch "$GNUPGHOME/signing-attempt"
exit 1
EOF
chmod +x "$work/bin/"*
for filter in '/^Valid-Until:/d' 's/^Valid-Until:.*/Valid-Until: Sat, 01 Jan 2000 00:00:00 +0000/'; do
    if FILTER="$filter" PATH="$work/bin:$PATH" bash "$helper" "$1" "$work/invalid" "$signer" 2>"$work/error"; then
        echo 'Staged invalid metadata' >&2
        exit 1
    fi
    grep -F 'Refusing to sign Release' "$work/error"
    [[ ! -e $work/invalid && ! -e $GNUPGHOME/signing-attempt ]]
done
