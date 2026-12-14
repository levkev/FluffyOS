# dev68 offline installer qualification

The internal amd64 image built from `2580af1295ff2508f18e797f288a9f4ea61d60a9` passed the offline, unencrypted VM checks in [#283](https://github.com/levkev/FluffyOS/issues/283). Keep distribution on hold. The separate [encrypted run](https://github.com/levkev/FluffyOS/issues/374) below used the same dev68 image.

## Image and evidence

Only calamares, calamares-data, libcalamares3.3 and libcalamaresui3.3 changed from the dev67 input set. Each is now `3.3.14-0ubuntu25+fluffyos6`. The other 289 package inputs stayed unchanged. The EFI files and kernel matched dev67 byte for byte. The artwork check covered all twelve wallpapers.

| Internal file | SHA-256 |
| --- | --- |
| FluffyOS-0.1.0-dev68-amd64.iso (5,611,454,464 bytes) | `09e736884df0e94ff1e2258dfb90e17422ca8e88057a152f3412df850811350a` |
| handoff.sha256 (316 entries) | `8133e6b525a0dba49ad42ff89b1b0ea8ea0e5624070515b4a1f1ba07b33dfb31` |
| verification/runtime.sha256 (38 entries) | `7b2599a54b8c85460054d9438b4cda0f96826b56ce08c49fd730645ffd0b109c` |
| verification/encrypted.sha256 (13 entries) | `f453d08773bb71d035b1a86a9cadcd8868df6756f2829c3f26772d3f65b71196` |

Check each manifest from its containing directory with `sha256sum -c`. The runtime manifest covers the selected screenshots and audit records collected after the image handoff.

## Reproduce the resize test

Use QEMU with four virtual CPUs, 8 GiB RAM, OVMF Secure Boot, virtio graphics and no network adapter. Select Try FluffyOS. The wizard blocks progress without an installation target. For navigation, attach a blank disposable 32 GiB virtual disk and relaunch the wizard.

1. At 1280x800 and 100%, follow Welcome through Location and Keyboard to Customize in English. Return to Welcome.
2. With the wizard still open, switch to 800x600 at 125% (640x480 logical). Select Deutsch and advance to Standort.
3. Both scrollbars appeared. Tab scrolled the complete Zone selector into view. A second Tab moved to the next control. Shift+Tab returned to Zone and Space opened the list. See `verification/resize/tab1.png` and `resized-zone.png`.
4. Cancel and relaunch at the compact size. Scroll down to the language selector and select Deutsch. On Standort, Tab exposed Zone and Space opened it directly. See `fresh-tab.png` and `fresh-zone.png`. Both compact runs reached Anpassen.

## Offline installation and disk-only boot

In a separate VM, the live system reported Secure Boot, integrity lockdown, Wayland and only loopback. Choose Normal Installation and guided erase on the blank 40 GiB virtio disk. The installer completed. Shut down and boot with only that disk attached and fresh OVMF variables.

After graphical login, the installed guest reported Secure Boot enabled, integrity lockdown and active Plasma Wayland. The root filesystem was ext4 on /dev/vda2 and the EFI partition was FAT on /dev/vda1. All nine FluffyOS packages retained version 0.1.0~dev65. Package consistency checks passed, the live installer was absent and the system Flatpak scope was empty. The Hub, Bridge and six launcher icon hashes matched their expected values. See `verification/plain-install/installed-audit.txt`.

## Encrypted installation and offline file recovery

In a separate offline QEMU guest with three virtual CPUs and 6 GiB RAM, select Install FluffyOS from the chooser. Use guided erase on a new disposable 40 GiB virtio disk and select Encrypt system. After installation, boot with the ISO detached and fresh Secure Boot firmware variables. Unlock the disk and sign in to Plasma.

The guest reported Secure Boot, integrity lockdown and active Wayland. The EFI partition was 300 MiB FAT on /dev/vda1. The separate /boot filesystem was 4 GiB ext4 on /dev/vda2. The root filesystem was ext4 inside LUKS2 on /dev/vda3. The nine FluffyOS package versions, Hub and Bridge hashes and six launcher icons passed the installed audit. See `verification/encrypted-install/installed-audit.txt`.

For the recovery check, shut the guest down and hash its entire qcow2 file. Attach that disk read-only and add a separate blank 1 GiB virtual disk for the backup. Boot the same ISO in safe graphics mode and select Try FluffyOS.

- Secure Boot remained enabled and the kernel command line included `nomodeset`. The offline guide opened in Kate from `/usr/share/fluffyos/recovery.md`.
- The source disk and LUKS mapping were read-only. The ext4 mount reported `ro` and `norecovery`.
- The test copied the account's `.bashrc` and `.config/plasma-org.kde.plasma.desktop-appletsrc` to the separate disk. Both matched the originals byte for byte and by SHA-256 after remounting the backup read-only.
- After closing the mounts and mapping and shutting down, the complete source disk hash matched its pre-recovery value. See `verification/safe-recovery/recovery-audit.txt` and `source.txt` in the same folder.

This verifies offline file extraction with a known passphrase. Full system restoration, physical hardware and distribution clearance remain outside this run.

## Installed application views

For [#526](https://github.com/levkev/FluffyOS/issues/526), an offline WHPX
overlay of the plain dev68 installation booted from disk with standard UEFI,
four virtual CPUs, 8 GiB RAM and VirtIO graphics. This run tested application
layout. The Secure Boot results above come from separate runs.

On Plasma Wayland at 1280 × 800, Hub and Bridge both reported package
version `0.1.0~dev65`. To repeat the 36 initial views, set
`QT_SCALE_FACTOR=1.25` in Konsole. Apply each of `FluffyNeon`, `FluffyDawn`
and `FluffyHighContrast` with `plasma-apply-colorscheme`. For each scheme,
export `LANGUAGE=en` and then `LANGUAGE=de`. With each language, run
`fluffy-hub --page PAGE` separately for `home`, `games`, `tools`, `settings`
and `help`, then open `fluffy-bridge`. Close each window before the next.

All five navigation labels remained visible in both languages. German
Bridge instructions and the Dawn and High Contrast explanations on
Personalise wrapped within their windows. Games and Personalise continued
below the viewport. This sample excludes scrolled controls, system-wide
language changes, display scaling and physical graphics hardware.

In the internal `dev68-r13/` folder, check `SHA256SUMS` against
`afd1e7c0b13ffa64560bf4cd9d86cb3b290a9a9583f25d45fd816b690816b1dc`
and run `sha256sum -c SHA256SUMS` for the 36 captures and `versions.png`.
