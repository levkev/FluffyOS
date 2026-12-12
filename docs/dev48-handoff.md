# Dev48 internal engineering handoff

Dev48 is an amd64 FluffyOS review build based on Kubuntu 26.04.1 LTS. The ISO, packages, source archives and raw test evidence are staged under `D:/FluffyOS-dev/release-review/`. The paths in the artifact and screenshot tables are relative to that directory.

## Exact artifacts

| Artifact | Location |
| --- | --- |
| Bootable ISO | `dev48/FluffyOS-0.1.0-dev48-amd64.iso` |
| Image SHA-256 | `2cd566a0a95b80350edd258b4cdf2f05f9272df4f99cdb710793d17fdf46826a` |
| Image recipe archive at `a9ef88ea6d85d28560a36dffe9e98cf871c6d926` | `dev48/corresponding-source/FluffyOS-dev48-image.tar` |
| Package source archive at `c5386c4078ed1d421f49289973399de664fe2965` | `dev48/corresponding-source/fluffyos-0.1.0-dev48.tar.gz` |
| Nine FluffyOS packages and 33 unchanged build inputs | `dev48/packages/` and `dev45/packages/` |
| Retained source for rebuilt upstream packages | `dev45/corresponding-source/` |
| Pinned base hash, build tools and hashes for all 42 package inputs | `dev48/image-inputs.txt` |
| Exact filesystem, Debian and Snap inventories | `dev48/filesystem.manifest`, `dev48/packages.tsv` and `dev48/snaps.tsv` |
| Licence inventory and full Debian notices | `dev48/licenses.tsv`, `dev48/license-notices.tar.gz` and `dev48/snap-licenses.tsv` |
| Hash verification captured on the staging host | `dev48/verification/dev48-handoff-hashes.txt` |

From a Linux shell in the staging directory, check the ISO, both FluffyOS archives, the nine FluffyOS packages and the retained source bundle. In a build VM, use the pinned base in the [base manifest](../config/base-manifest.json), follow the [package build instructions](../README.md#build-local-debian-packages) and use the [image build guide](live-image.md) to rebuild the image. Compare the new input list to the 42 recorded hashes.

```sh
(cd dev48 && sha256sum -c image.sha256 new-inputs.sha256 image-recipe.sha256)
(cd dev45/corresponding-source && sha256sum -c SHA256SUMS)
```

## Screens from a running VM

| Screen | Actual screenshot |
| --- | --- |
| Default Fluffy Neon desktop in the dev48 live session | `dev48/verification/dev48-iso-live.png` |
| Default Fluffy Neon sign-in after encrypted installation | `dev48/verification/dev48-iso-signin.png` |
| Forest Green wallpaper 2 and matching card colours after applying the preset on dev48 | `dev48/verification/dev48-iso-profile-applied.png` |
| Opaque Fluffy High Contrast cards at 1280 × 800 | `dev48/verification/dev48-live-high-contrast.png` |
| Compact dev48 desktop at 800 × 600, before and after scrolling both card columns | `dev48/verification/dev48-live-compact.png` and `dev48/verification/dev48-live-compact-scrolled.png` |
| Encrypted installer summary and completion on dev48 | `dev48/verification/dev48-iso-summary.png` and `dev48/verification/dev48-iso-complete.png` |

At 800 × 600, scrolling exposed Power in the navigation column and Desktop help in the card column. Desktop help opened the Hub, Tab focused the first topic and Enter opened it. See `dev48/verification/dev48-live-compact-focus.png` and `dev48/verification/dev48-live-compact-article.png`.

The [supplied and derived asset inventory](../config/design-reference-manifest.json) records the canonical logo and its variants. The [preset wallpaper inventory](design/preset-wallpapers.md), [palette schema](../schemas/palette-v1.schema.json) and [theme capability matrix](../config/theme-capabilities.json) describe the production artwork and supported appearance controls.

## Upgrade, recovery and removal

Use the [signed APT staging guide](signed-repository.md) and [package upgrade checks](package-upgrades.md) for development updates. Dev48 was tested with a disposable key and a saved dev47 appearance profile. The [offline recovery guide](recovery.md) covers profile restore, the Breeze reset, previous kernels, read-only file backup and interrupted package upgrades.

To remove the FluffyOS desktop packages, first export any profile you need, back up user files and switch to the Breeze global theme with its desktop layout. Review the proposed package removal in the first command. Proceed only if the transaction retains Kubuntu and Plasma. For dev48 ISO installations, restore the system themes below before rebooting. Then check Dolphin and your launcher data. The [acceptance matrix](test-matrix.md) records the package and file checks.

```sh
set -- fluffyos-branding fluffyos-bridge fluffyos-desktop fluffyos-desktop-widgets \
  fluffyos-gaming fluffyos-hub fluffyos-plasma-theme fluffyos-translations fluffyos-wallpapers
apt-get --simulate remove "$@"
sudo apt-get remove --no-auto-remove "$@"
dpkg --audit
sudo apt-get check
```

### Restore the Kubuntu sign-in and boot themes

The dev48 ISO also writes system-level themes. After the package removal, SDDM can show nearly white text on a white background because its override still references the removed wallpaper. Follow this step before rebooting. If you have already rebooted and cannot read the sign-in screen, switch to a text console with **Ctrl+Alt+F3** and sign in there.

Inspect `/etc/sddm.conf.d/40-fluffyos-theme.conf` and `/etc/xdg/kscreenlockerrc` first. Run the block only when they contain the original two-line [sign-in override](../config/live/sddm.conf) and [lock-screen override](../config/live/kscreenlockerrc). Preserve any administrator edits separately. The commands back up both files and the current Plymouth settings in a new root-only directory, then restore the installed Kubuntu themes and rebuild the boot image.

```sh
sudo bash <<'SH'
set -euo pipefail
themes=/usr/share/plymouth/themes
sddm=/etc/sddm.conf.d/40-fluffyos-theme.conf
locker=/etc/xdg/kscreenlockerrc
grep -qx 'Current=fluffyos' "$sddm"
grep -qx 'Image=file:///usr/share/wallpapers/FluffyNeonCity/contents/images/1672x941.png' "$locker"
if [[ $(wc -l < "$sddm") != 2 || $(wc -l < "$locker") != 2 ]]; then
    echo 'Unexpected settings found. Review both files before moving them.' >&2
    exit 1
fi
test -r "$themes/kubuntu-logo/kubuntu-logo.plymouth"
test -r "$themes/kubuntu-text/kubuntu-text.plymouth"
test -r /etc/sddm.conf.d/20-kubuntu.conf
update-alternatives --list default.plymouth | grep -Fx "$themes/kubuntu-logo/kubuntu-logo.plymouth"
update-alternatives --list text.plymouth | grep -Fx "$themes/kubuntu-text/kubuntu-text.plymouth"
backup=$(mktemp -d /root/fluffyos-branding-XXXXXX)
printf 'Saved settings: %s\n' "$backup"
update-alternatives --query default.plymouth > "$backup/default.plymouth.txt"
update-alternatives --query text.plymouth > "$backup/text.plymouth.txt"
mv -- "$sddm" "$locker" "$backup/"
update-alternatives --set default.plymouth "$themes/kubuntu-logo/kubuntu-logo.plymouth"
update-alternatives --set text.plymouth "$themes/kubuntu-text/kubuntu-text.plymouth"
update-initramfs -u -k all
printf 'Kubuntu sign-in, lock-screen fallback and boot theme restored.\n'
SH
```

After a successful run, reboot and verify that the disk-unlock prompt, sign-in and screen lock are readable. To re-enable the saved themes, restore the two files to their original paths, reselect the recorded Plymouth alternatives after reinstalling the artwork packages, and rebuild the boot image again.

The dev48 removal test used a disposable overlay of the encrypted install. The APT simulation and transaction selected only the nine FluffyOS packages, and the audits passed. A document, local wallpaper and application launcher matched their pre-removal SHA-256 hashes. After a cold boot with the reset, disk unlock, sign-in, the lock screen and Dolphin worked. The original virtual disk hash matched before and after the overlay test. The uncorrected and restored sign-in screens are recorded in `dev48/verification/dev48-package-removed-signin.png` and `dev48/verification/dev48-kubuntu-signin-restored.png`. [Removal qualification](https://github.com/levkev/FluffyOS/issues/161), [automatic greeter restoration follow-up](https://github.com/levkev/FluffyOS/issues/162)

Removing the nine FluffyOS packages and resetting the themes leaves the image's rebuilt Plasma Workspace and Welcome packages installed. Restoring upstream versions of those packages still needs verification. [Kubuntu package migration](https://github.com/levkev/FluffyOS/issues/163)

## Qualification status

The [test matrix](test-matrix.md) records coverage across development builds. The [dev48 qualification](internal-candidate.md#dev48) identifies checks run against this exact image, including an encrypted offline install, Secure Boot, a saved-profile upgrade and a verified read-only recovery copy. Advertised disk coverage is guided ext4 in disposable UEFI guests. Other filesystem, encryption and physical-device combinations require their own verification.

- Repeat the physical boot, display, controller and audio checks on supported hardware. [Physical qualification](https://github.com/levkev/FluffyOS/issues/55)
- Run the matched base and FluffyOS workloads on that hardware and collect frame times and power measurements. [Performance qualification](https://github.com/levkev/FluffyOS/issues/84)
- Launch a Steam-managed Proton title and exercise its mod flow with an authorized signed-in library. [Steam qualification](https://github.com/levkev/FluffyOS/issues/133)
- Investigate the first QEMU TCG live boot panic. A repeat with the unchanged kernel command line reached the Wayland desktop with Secure Boot enabled. [QEMU boot follow-up](https://github.com/levkev/FluffyOS/issues/157)

The build remains internal. The [distribution review](distribution-review.md) records attribution, source obligations, original code and artwork terms, and the remaining distribution decisions. Keep the reviewed image hash with any future approval. [Release review](https://github.com/levkev/FluffyOS/issues/79)
