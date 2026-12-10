# FluffyOS internal review builds

## Dev37

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev37-amd64.iso` |
| SHA-256 | `8c0e0acea26ee281fe82e17426842e1ca47efb90b29eb19598daee9a00b3bca4` |
| Build checkout | `671cedcff2ef340f1eef5f643f98a4e146a1ba92` |
| Base | Kubuntu 26.04.1 LTS, Resolute, amd64 |
| Kernel in media | Linux 7.0.0-30-generic |
| Inventory | 2,302 installed Debian packages and 10 distinct bundled Snap payload hashes |

The local review bundle contains the exact ISO, build inputs, nine FluffyOS packages, package and Snap inventories, corresponding source and verification evidence. Every media checksum passed. The signed EFI components and kernel match the pinned Kubuntu base byte-for-byte. The image passed sanitization and the nine staged package binaries match the build input hashes.

All 17 package tests passed. In Plasma Wayland at 1280 × 800, the Studio layout with a 76 px left dock and the Midnight Stealth profile import kept the desktop composition on-screen. Restoring the previous profile restored the Neon palette, wallpaper, bottom dock and card placement. The standalone dock Undo action restored the panel and left the cards visible with a wider right margin. [Work-area fix](https://github.com/levkev/FluffyOS/pull/94), [dock Undo follow-up](https://github.com/levkev/FluffyOS/issues/96)

The exact image reached the live Fluffy Neon desktop under Secure Boot in QEMU TCG. The console reported Secure Boot enabled and integrity lockdown. A separate WHPX boot reached the live desktop through the safe graphics entry with `nomodeset`. [Image qualification](https://github.com/levkev/FluffyOS/issues/95)

The normal offline installer created a 300 MiB FAT32 EFI partition and an ext4 system partition on a blank 40 GiB VirtIO disk. With an empty optical drive, a cold boot reached branded sign-in and Fluffy Neon on Wayland. All nine dev37 packages were present, the live installer commands were absent, and `dpkg --audit` returned no findings. The six Hub routes rendered on Wayland and the unsupported route exited with status 1.

An isolated signed APT repository upgraded all nine dev36 packages to dev37. It verified both release signatures, refreshed the index twice, passed the installed-package and dependency checks, and rejected a repository scoped to an unrelated key. [Signed repository](signed-repository.md)

Physical boot, native performance, signed-in Steam tests and public distribution decisions remain open. [Test matrix](test-matrix.md), [distribution review](distribution-review.md)

## Dev36

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev36-amd64.iso` |
| SHA-256 | `c9e725e1c78be239a8ba80f9e342bedbc47afd5d9cc9a24b05444930ea56ea77` |
| Build checkout | `a43218bf65ba509f5a7796079b754faa681bd5e2` |
| Base | Kubuntu 26.04.1 LTS, Resolute, amd64 |
| Kernel in media | Linux 7.0.0-30-generic |
| Inventory | 2,302 installed Debian packages and 10 distinct bundled Snap payload hashes |

The internal review bundle contains the exact ISO, input and output hashes, the nine FluffyOS Debian packages, the filesystem manifest, the Debian and Snap inventories, and the corresponding source archive with project patches and pinned Ubuntu sources. The image passed every media checksum and the sanitization checks. The kernel and signed EFI components match the verified Kubuntu base byte-for-byte.

All 17 package tests passed. In a disposable Plasma Wayland session, the System card stopped its CPU and RAM subscriptions in effective Gaming Mode and when the session was locked. Unlocking during a tracked KMines session left the readings paused until the game exited. In the dev35 game test, System Monitor continued to display CPU and RAM. [Gaming Mode verification](https://github.com/levkev/FluffyOS/pull/88), [screen lock verification](https://github.com/levkev/FluffyOS/pull/89)

An isolated signed APT repository upgraded all nine dev35 packages to dev36 and passed the installed-package and dependency checks. The test verified both release signatures, refreshed the index twice, and rejected the same repository when it was scoped to an unrelated key. [Signed repository](signed-repository.md)

The exact dev36 media reached the live Fluffy Neon desktop under Secure Boot in QEMU TCG. The console reported Secure Boot enabled and integrity lockdown. A separate QEMU WHPX boot via the safe graphics entry reached the live desktop with `nomodeset` on the kernel command line. The packaged Plymouth text theme rendered its FluffyOS title and progress dots when explicitly selected in a disposable live session. Automatic selection on hardware without a graphics path remains open.

Dev36 completed a normal, offline guided installation in QEMU WHPX on a blank 40 GiB VirtIO disk. The installer created a 300 MiB FAT32 EFI partition and an ext4 system partition. A cold boot with the optical drive empty reached branded sign-in and Fluffy Neon. All nine dev36 packages were installed, Calamares and the live installer prompt were absent, and `dpkg --audit` returned no findings. The six Hub routes passed their smoke checks and an unknown route was rejected. [Image qualification](https://github.com/levkev/FluffyOS/issues/90)

The matched QEMU WHPX run used three one-minute samples with KMines open in effective Gaming Mode and both card subscriptions paused. Median guest CPU was 0.32% of one vCPU and median process PSS was 1354.14 MiB. The virtual run covers desktop overhead in this configuration. Native game frame times and power measurements remain open. [Performance baseline](https://github.com/levkev/FluffyOS/pull/85)

The owner requested internal review. Physical GPU, display, controller, audio, frame-time and power qualification remain open. Code and artwork distribution terms and the public distribution route remain undecided. [Hardware qualification](https://github.com/levkev/FluffyOS/issues/55), [performance qualification](https://github.com/levkev/FluffyOS/issues/84), [distribution review](distribution-review.md)

## Dev34

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev34-amd64.iso` |
| SHA-256 | `b1a804c6214400b3a07bed7d3b872d00fb664f398479a8181fd12f775ecdfdf8` |
| Build checkout | `0a721061c6ae7f7a7713a7521cef2fbe46038bb1` |
| Base | Kubuntu 26.04.1 LTS, Resolute, amd64 |
| Kernel in media | Linux 7.0.0-30-generic |
| Inventory | 2,302 installed Debian packages and 10 distinct bundled Snap payload hashes |

The internal handoff includes the exact input hashes, media manifest, Debian source package names and versions, copyright file paths and Snap hashes. Regenerate the inventory in a disposable build VM after verifying the image checksum.

The handoff's `corresponding-source` directory contains the dev34 Git source archive and the pinned Ubuntu source packages for Calamares and the live chooser. The Git archive includes the patches and build helpers. The Ubuntu archives were verified against the SHA-256 digests in their source descriptors. Their descriptor hashes match the image build helpers. The directory includes its own `SHA256SUMS` file.

```sh
sudo bash tools/collect-image-inventory.sh FluffyOS-0.1.0-dev34-amd64.iso dev34-inventory
```

The dev34 image passed all media checksums. Its EFI binaries and kernel match the pinned base byte-for-byte. Its live initramfs retains the original prefix and adds the Plymouth archive. In QEMU with Secure Boot OVMF, this exact image showed the branded splash and reached Plasma. The live console reported Secure Boot enabled and integrity lockdown. The terminal summary ran as dev34 and the recovery guide was present. A separate UEFI boot via the safe graphics entry reached the live desktop with `nomodeset`.

Dev34 completed a guided UEFI ext4 install offline on a new 40 GiB VirtIO disk. With the ISO detached, the cold boot reached branded sign-in and Fluffy Neon Plasma. All nine dev34 packages remained installed. Calamares and the live installer prompt were absent, and the package audit was clear. An earlier image also qualified the installer-registered signed boot entry under Secure Boot. Recovery files copied from the Secure Boot live session matched the originals on the installed disk. [Installer evidence](https://github.com/levkev/FluffyOS/issues/67), [Plymouth evidence](https://github.com/levkev/FluffyOS/pull/76), [recovery evidence](https://github.com/levkev/FluffyOS/pull/78)

The Debian package series passed the saved-state upgrade, interrupted-update recovery and isolated signed APT tests. A separate dev34 VM booted the newer Ubuntu 7.0.0-48 kernel, then booted the retained 7.0.0-30 kernel through GRUB's **Advanced options** and reached the same Plasma desktop. In a disposable overlay, Breeze and Dolphin remained usable after removing the nine FluffyOS packages, and the document and Bottles fixture hashes matched. [Package upgrades](package-upgrades.md), [signed repository](signed-repository.md)

Physical GPU, display, controller and audio support, performance comparisons, and Plymouth's text fallback remain under qualification. Encryption and snapshot-based recovery require their own supported profiles. Public distribution depends on the source and artwork decisions in the distribution review. [Test matrix](test-matrix.md), [distribution review](distribution-review.md)
