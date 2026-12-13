# dev68 offline installer qualification

The internal amd64 image built from `2580af1295ff2508f18e797f288a9f4ea61d60a9` passed the offline, unencrypted VM checks in [#283](https://github.com/levkev/FluffyOS/issues/283). Keep distribution on hold. The encrypted installation and recovery results for dev67 do not establish those results for dev68.

## Image and evidence

Only calamares, calamares-data, libcalamares3.3 and libcalamaresui3.3 changed from the dev67 input set. Each is now `3.3.14-0ubuntu25+fluffyos6`. The other 289 package inputs stayed unchanged. The EFI files and kernel matched dev67 byte for byte. The artwork check covered all twelve wallpapers.

| Internal file | SHA-256 |
| --- | --- |
| FluffyOS-0.1.0-dev68-amd64.iso (5,611,454,464 bytes) | `09e736884df0e94ff1e2258dfb90e17422ca8e88057a152f3412df850811350a` |
| handoff.sha256 (316 entries) | `8133e6b525a0dba49ad42ff89b1b0ea8ea0e5624070515b4a1f1ba07b33dfb31` |
| verification/runtime.sha256 (38 entries) | `7b2599a54b8c85460054d9438b4cda0f96826b56ce08c49fd730645ffd0b109c` |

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
