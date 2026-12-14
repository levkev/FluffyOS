# Stage a signed FluffyOS package repository

Use a Kubuntu 26.04 build VM with `apt-utils`, `python3` and `gnupg`. Build all nine FluffyOS Debian packages from the same checkout. Keep the package directory, signed staging directory and test key in the disposable VM for verification.

The signer must have the corresponding signing key in GnuPG. For the test, use a disposable signing key scoped to that VM. For release preparation, record the designated maintainer, fingerprint, expiry, and key rotation and revocation process. Export only the public key for APT. Keep the backup and revocation material under the maintainer's control.

```sh
bash tools/stage-apt-repository.sh /path/to/packages /path/to/new-repository SIGNER_FINGERPRINT
gpg --export SIGNER_FINGERPRINT > fluffyos-archive.gpg
gpgv --keyring "$PWD/fluffyos-archive.gpg" /path/to/new-repository/dists/resolute/InRelease
```

Use the full signing fingerprint in both commands. The helper builds amd64 indexes for Resolute, signs both release formats and expires the metadata after 14 days. For each update, stage and verify a new directory before making it available to clients. Retain old package files for clients whose metadata still references them.

## Check an update before signing

For the first stage, use the three arguments above. For updates, supply the previous verified staging directory as a fourth argument. Use its original nine-package index. Verify that index against the signed release metadata before using it as the baseline. The script trusts this local input and does not authenticate it.

```sh
bash tools/stage-apt-repository.sh /path/to/packages /path/to/new-repository SIGNER_FINGERPRINT /path/to/previous-repository
```

The check compares package names, architectures and SHA-256 hashes. A metadata refresh or key rollover can reuse identical packages at the same version. If any package changes, give all nine a higher Debian version. A lower version or an incomplete baseline stops staging before signing. Omitting the fourth argument skips the comparison.

Run `bash tests/apt-version-test.sh` in the build VM to exercise these paths with temporary packages and a disposable signing key.

## Verify in a disposable installed VM

1. Use signed metadata from a new stage and the separately verified public key. Place the repository and key in paths readable by APT. Use an isolated source list and separate lists directory for the test, with the source below.

   ```text
   deb [signed-by=/path/to/fluffyos-archive.gpg] file:/path/to/new-repository resolute main
   ```

2. Run `apt-get update` twice with the isolated source configuration. Check that `apt-cache policy fluffyos-desktop` shows the expected new version from the staged repository. Upgrade the nine packages and run `dpkg --audit` and `apt-get check`.
3. With a separate empty lists directory, point that same test source at an unrelated keyring and confirm that a refresh fails. Restore the correct source and key. Confirm that the normal Ubuntu archive sources are still present.
4. Verify [saved-state compatibility](package-upgrades.md) and exercise [recovery for an interrupted update or unavailable source](recovery.md).

The image continues to use the base's signed archive for base-system updates. For an approved FluffyOS package channel, use a separate source with its own `Signed-By` keyring. [APT repository metadata](https://manpages.ubuntu.com/manpages/jammy/man1/apt-ftparchive.1.html)

## Rehearse a planned signing key change

Use two disposable signing keys and stage the same nine packages twice, once per signer. Verify both `InRelease` and `Release.gpg` against the corresponding public key. Check the full fingerprints against the expected signers. Keep the test keyrings scoped to the isolated source with `Signed-By`.

Start with empty APT lists for each cell. During the [dev67 rehearsal](https://github.com/levkev/FluffyOS/issues/350), APT accepted four combinations and rejected the other two with exit status 100 and `NO_PUBKEY`.

| Client keyring | Original signer | Replacement signer |
| --- | --- | --- |
| Original key only | Accept | Reject |
| Both keys | Accept | Accept |
| Replacement key only | Reject | Accept |

Then keep one source URI and one lists directory to exercise a returning client.

1. Refresh with the original key and signer. Add the replacement public key to the client keyring while the original signer is still in use.
2. Switch the staged repository to the replacement signer. Verify the cached `InRelease` against the replacement public key alone before removing the original key from the test keyring.
3. Refresh again. Present the original signed metadata as a changed file. With `APT::Update::Error-Mode` set to `any`, require a failed refresh and compare the cached `InRelease` byte for byte with the last verified replacement copy. A cached package listing alone cannot establish refresh success.
4. Restore the replacement stage and require a successful refresh. Compare Ubuntu source file hashes with the baseline.

### Replay the internal dev67 check

In `release-review/dev67-rollover/`, verify that `sha256sum SHA256SUMS` reports `f288d148e83570a7fc4907f9084533d19f930e6d51c53e03b7922564c8e9eb32`, then run `sha256sum --strict -c SHA256SUMS`. Keep the original evidence intact.

Copy `public.tgz`, the current staging helper as `current-stage.sh` and an `inputs.tar` containing the nine pinned dev65 application packages at its root into `/tmp/` in a fresh test VM. Run the following as a regular user. Extract only the replay inputs so the new stages start empty.

```sh
set -eu
mkdir /tmp/sign
cd /tmp/sign
mkdir pkgs
tar -xzf /tmp/public.tgz test.sh warm.sh expected.sha256 stage.sh
cmp stage.sh /tmp/current-stage.sh
cp /tmp/inputs.tar .
bash test.sh > fresh.log 2>&1
bash warm.sh > cached.log 2>&1
grep -E '^(ACCEPT|REJECT|ROTATION_PASS)' fresh.log
grep -E '^(trust=|WARM_PASS)' cached.log
cmp before after
sha256sum -c before
```

Check for `ROTATION_PASS` and `WARM_PASS`. All nine downloads matched the dev67 input hashes in the fresh-list test. The returning client retained the verified replacement metadata on rejection and recovered on retry. The Ubuntu source hashes stayed unchanged. Discard the VM and its test keys after review.

This exercise uses local files and identical package versions. HTTP caching, production key delivery and emergency revocation remain separate release tasks.

## Verify rejection of a revoked test signer

The [dev67 revocation rehearsal](https://github.com/levkev/FluffyOS/issues/352) tested a different failure from planned rollover. The client still had the original public key, now marked revoked, alongside the replacement. With strict update errors enabled, APT returned 100 and reported `REVKEYSIG` in all three cases.

| Client state | Metadata offered | Result after rejection |
| --- | --- | --- |
| Empty lists | `InRelease` | No active package index |
| Empty lists | `Release` and `Release.gpg` | No active package index |
| Previously trusted lists | Unchanged `InRelease` | Earlier cached copy remained byte-identical |

A failed refresh left the returning client with metadata signed by the revoked key. Stop the test upgrade at that point. For recovery, the fixture switched the same local URI to the replacement stage and required a successful refresh. It compared the cached `InRelease` with the replacement file and verified its signature using only the replacement public key. Ubuntu source file hashes stayed unchanged.

For an internal replay, check `release-review/dev67-revocation/SHA256SUMS` against SHA-256 `780aa101b4821c59b09cf0d07fd506312635745c0c2c15846ca0c9004eac1202` and run `sha256sum --strict -c SHA256SUMS` in that folder. Follow its README in a fresh, isolated VM. The fixture creates one-day test keys and revokes only its own original signer. Compare the two pairs of hashes in `records.tgz` under `recovery.log` and check for `PREVIOUS_CACHE_RETAINED` and `RECOVERY_PASS`.

Both stages used the same package bytes. The rehearsal covers local APT behaviour with a supplied keyring. Distribution of revocation information and authentication of replacement keys on deployed machines remain open.
