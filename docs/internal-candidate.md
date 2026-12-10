# FluffyOS dev34 internal review build

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev34-amd64.iso` |
| SHA-256 | `b1a804c6214400b3a07bed7d3b872d00fb664f398479a8181fd12f775ecdfdf8` |
| Build checkout | `0a721061c6ae7f7a7713a7521cef2fbe46038bb1` |
| Base | Kubuntu 26.04.1 LTS, Resolute, amd64 |
| Kernel in media | Linux 7.0.0-30-generic |
| Inventory | 2,302 installed Debian packages and 10 distinct bundled Snap payload hashes |

The internal handoff includes the exact input hashes, media manifest, Debian source package names and versions, copyright file paths and Snap hashes. Regenerate the inventory in a disposable build VM after verifying the image checksum.

```sh
sudo bash tools/collect-image-inventory.sh FluffyOS-0.1.0-dev34-amd64.iso dev34-inventory
```

The dev34 image passed all media checksums. Its EFI binaries and kernel match the pinned base byte-for-byte. Its live initramfs retains the original prefix and adds the Plymouth archive. In QEMU with Secure Boot OVMF, this exact image showed the branded splash and reached Plasma. The live console reported Secure Boot enabled and integrity lockdown. The terminal summary ran as dev34 and the recovery guide was present.

Earlier images qualified the offline, guided UEFI ext4 install and cold boot, including Secure Boot with the installer-registered shim, installer cleanup and graphical sign-in. The dev32 image with the same graphical boot artwork completed an offline install and displayed the FluffyOS splash after the ISO was detached. Recovery files copied from the Secure Boot live session matched the originals on the installed disk. [Installer evidence](https://github.com/levkev/FluffyOS/issues/67), [Plymouth evidence](https://github.com/levkev/FluffyOS/pull/76), [recovery evidence](https://github.com/levkev/FluffyOS/pull/78)

The Debian package series passed the saved-state upgrade, interrupted-update recovery and isolated signed APT tests. A separate dev34 VM booted the newer Ubuntu 7.0.0-48 kernel, then booted the retained 7.0.0-30 kernel through GRUB's **Advanced options** and reached the same Plasma desktop. Use the package upgrade and signing guides to reproduce those checks. [Package upgrades](package-upgrades.md), [signed repository](signed-repository.md)

Physical GPU, display, controller and audio support, performance comparisons, and Plymouth's text fallback remain under qualification. Encryption and snapshot-based recovery require their own supported profiles. Public distribution depends on the source and artwork decisions in the distribution review. [Test matrix](test-matrix.md), [distribution review](distribution-review.md)
