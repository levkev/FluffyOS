# Stage a signed FluffyOS package repository

Use a Kubuntu 26.04 build VM with `apt-utils` and `gnupg`. Build all nine FluffyOS Debian packages from the same checkout. Keep the package directory, signed staging directory and test key in the disposable VM for verification.

The signer must have the corresponding signing key in GnuPG. For the test, use a disposable signing key scoped to that VM. For release preparation, record the designated maintainer, fingerprint, expiry, and key rotation and revocation process. Export only the public key for APT. Keep the backup and revocation material under the maintainer's control.

```sh
bash tools/stage-apt-repository.sh /path/to/packages /path/to/new-repository SIGNER_FINGERPRINT
gpg --export SIGNER_FINGERPRINT > fluffyos-archive.gpg
gpgv --keyring "$PWD/fluffyos-archive.gpg" /path/to/new-repository/dists/resolute/InRelease
```

Use the full signing fingerprint in both commands. The helper builds amd64 indexes for Resolute, signs both release formats and expires the metadata after 14 days. For each update, stage and verify a new directory before making it available to clients. Retain old package files for clients whose metadata still references them.

## Verify in a disposable installed VM

1. Use signed metadata from a new stage and the separately verified public key. Place the repository and key in paths readable by APT. Use an isolated source list and separate lists directory for the test, with the source below.

   ```text
   deb [signed-by=/path/to/fluffyos-archive.gpg] file:/path/to/new-repository resolute main
   ```

2. Run `apt-get update` twice with the isolated source configuration. Check that `apt-cache policy fluffyos-desktop` shows the expected new version from the staged repository. Upgrade the nine packages and run `dpkg --audit` and `apt-get check`.
3. With a separate empty lists directory, point that same test source at an unrelated keyring and confirm that a refresh fails. Restore the correct source and key. Confirm that the normal Ubuntu archive sources are still present.
4. Verify [saved-state compatibility](package-upgrades.md) and exercise [recovery for an interrupted update or unavailable source](recovery.md).

The image continues to use the base's signed archive for base-system updates. For an approved FluffyOS package channel, use a separate source with its own `Signed-By` keyring. [APT repository metadata](https://manpages.ubuntu.com/manpages/jammy/man1/apt-ftparchive.1.html)
