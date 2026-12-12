# Build and test a FluffyOS live image

Use an amd64 Kubuntu 26.04 build VM with at least 20 GiB free on a Linux filesystem that supports OverlayFS. The output directory holds the temporary filesystem and ISO during the build.

1. Download the Kubuntu image in [the base manifest](../config/base-manifest.json). Verify the Kubuntu release checksum manifest signature with the listed signer fingerprint and confirm the ISO checksum. The builder also rejects an ISO whose SHA-256 differs from the pinned value.
2. [Build the matching FluffyOS Debian packages](../README.md#build-local-debian-packages). Put the nine component packages from one build into an empty directory.
3. Enable the official Kubuntu APT source entries in the disposable build VM. Fetch the pinned Calamares source into a build directory with `apt-get source --download-only calamares=3.3.14-0ubuntu25`. From that directory, install its build dependencies with `sudo apt-get build-dep ./calamares_3.3.14-0ubuntu25.dsc`. The FluffyOS helper verifies the source descriptor, applies the partition legend palette and installer layout fixes, then stages the four matching Calamares runtime packages.
4. Fetch `calamares-settings-ubuntu=1:26.04.12` and install its build dependencies with `sudo apt-get build-dep ./calamares-settings-ubuntu_26.04.12.dsc`. The local build stages the two matching common packages with German strings for package selection.
5. In a build directory, fetch the live chooser source with `apt-get source --download-only kubuntu-installer-prompt=26.04.3` and install its prerequisites with `sudo apt-get build-dep ./kubuntu-installer-prompt_26.04.3.dsc`. The chooser build keeps the existing language, network and installer controls.
6. Fetch the pinned Plasma Welcome update with `apt-get source --download-only plasma-welcome=6.6.7-0ubuntu0.1` and install its prerequisites with `sudo apt-get build-dep ./plasma-welcome_6.6.7-0ubuntu0.1.dsc`. The local build opens native Network Settings from the network page and uses the stock startup and first-login behavior.
7. Fetch `plasma-workspace=4:6.6.6-0ubuntu0.1` from a signed Ubuntu source index. The 15 September 2026 snapshot at `https://snapshot.ubuntu.com/ubuntu/20260915T000000Z/` provides this version in `resolute-updates` under `universe`. Use the Ubuntu archive keyring and disable date expiry only on that historical snapshot entry. Install the prerequisites with `sudo apt-get build-dep ./plasma-workspace_6.6.6-0ubuntu0.1.dsc`. The local build keeps the first pre-resize work area, lets Plasma start while the image wallpaper loads, and stages the matching packages listed in `config/live/plasma-workspace-runtime.txt`.
8. Fetch `software-properties=0.120.1` from the signed `resolute-updates` main source index in the same Ubuntu snapshot. Install its build dependencies with `sudo apt-get build-dep ./software-properties_0.120.1.dsc`. The local build preserves APT policy when the Qt tool displays the saved update settings. Keep the verified descriptor, source archive and the three matching runtime packages with the image inputs. [Ubuntu Software Properties source](https://packages.ubuntu.com/source/resolute-updates/admin/software-properties)
9. Add the pinned runtime dependencies from the configured Kubuntu APT repositories. The image installs the matching Kubuntu update of `libplasma7`, `libplasmaquick7` and `plasma-desktoptheme` for Plasma Welcome. Enable i386 on the disposable build guest and use the signed Ubuntu Resolute indexes with Multiverse enabled to obtain the [Steam runtime inputs](../config/live/steam-runtime.txt). The list pins versions and file hashes for the native bootstrap, device rules, 32-bit Mesa and audio libraries, and their matching 64-bit dependencies. Retain the verified Debian files with the build inputs because older version pins can disappear from the current archive. [Ubuntu Steam installer](https://packages.ubuntu.com/en/resolute/steam-installer)

Run the following from the repository root. Set the paths to your build inputs and output. Keep any staged Steam runtime files in the package directory and skip their download command when those files are already present.

```sh
sudo apt update
sudo apt install xorriso squashfs-tools cpio
sudo dpkg --add-architecture i386
sudo apt-get update --error-on=any
checkout=$PWD
packages=/path/to/deb-inputs
installer_source=/path/to/calamares_3.3.14-0ubuntu25.dsc
settings_source=/path/to/calamares-settings-ubuntu_26.04.12.dsc
chooser_source=/path/to/kubuntu-installer-prompt_26.04.3.dsc
welcome_source=/path/to/plasma-welcome_6.6.7-0ubuntu0.1.dsc
workspace_source=/path/to/plasma-workspace_6.6.6-0ubuntu0.1.dsc
software_properties_source=/path/to/software-properties_0.120.1.dsc
base=/path/to/kubuntu-26.04.1-desktop-amd64.iso
output=/path/to/FluffyOS-development-amd64.iso
bash tools/build-live-installer.sh "$installer_source" "$packages"
bash tools/build-live-settings.sh "$settings_source" "$packages"
bash tools/build-live-chooser.sh "$chooser_source" "$packages"
bash tools/build-image-welcome.sh "$welcome_source" "$packages"
bash tools/build-image-plasma-workspace.sh "$workspace_source" "$packages"
bash tools/build-image-software-properties.sh "$software_properties_source" "$packages"
(cd "$packages" && xargs -r apt-get download < "$checkout/config/live-dependencies.txt")
(cd "$packages" && awk '{print $1}' "$checkout/config/live/steam-runtime.txt" |
    sed 's/:all=/=/' | xargs -r apt-get download)
sudo bash tools/build-live-image.sh "$base" "$packages" "$output"
```

The builder enables i386 in the image and installs the local packages in a separate mount and network namespace. APT resolves their installation order with an empty source list and refuses package removals. The builder checks the package database and records i386 entries with their architecture suffix in the image manifest. Steam downloads its client on first launch when a network is available. The image carries the Ubuntu bootstrap and host packages and starts with a fresh user profile.

Run `QT_QPA_PLATFORM=offscreen python3 tests/software-properties-qt-policy.py` in a Kubuntu guest with the rebuilt Software Properties packages installed. The regressions cover loading saved APT policy, saving an explicit change in the Qt Updates tab, and exiting Software Sources before or after driver detection finishes.

The package-selection regression loads the rebuilt plugin and the staged FluffyOS branding, switches English → German → English, and checks that the selected installation mode survives. In a disposable Kubuntu guest with the Calamares development libraries, set `module` to the extracted or installed plugin and `branding` to the installer descriptor with the matching `lang` directory.

```sh
g++ -std=c++17 -I/usr/include/libcalamares tests/calamares-package-selection-language.cpp \
    -o calamares-package-selection-language $(pkg-config --cflags --libs Qt6Widgets) -lcalamaresui -lcalamares
QT_QPA_PLATFORM=offscreen ./calamares-package-selection-language "$module" "$branding"
```

The builder sets the Fluffy Neon desktop defaults, adds FluffyOS branding to Plymouth, Calamares, SDDM and the Plasma lock screen, and replays the source ISO's boot configuration. The live initrd appends a Plymouth archive to the original initrd. The 192 × 128 Plymouth watermark is a scaled copy of the supplied brand asset and uses the native spinner and text fallback. The output includes a SHA-256 file and a record of the build tools and package hashes. The ISO includes the installed package manifest at `/casper/filesystem.manifest`.

From the output directory, run `sha256sum -c FluffyOS-development-amd64.iso.sha256`. Boot the image in a new UEFI VM with 8 GiB RAM and an empty virtual disk or no disk. Confirm that GRUB offers **Try or Install FluffyOS** and **FluffyOS (safe graphics)**. Select the first entry and check that the wolf-and-star logo, FluffyOS title and spinner fit on the boot display. Then choose **Try FluffyOS** in the live chooser. In Konsole, check the session and package version, then open Fluffy Hub.

```sh
test "$XDG_SESSION_TYPE" = wayland
dpkg-query -W fluffyos-desktop
kreadconfig6 --file kdeglobals --group KDE --key LookAndFeelPackage
fluffy-hub
```

Expect `org.fluffyos.neon` from the configuration check. Verify the wallpaper, panels, desktop widgets and Hub window on the first login. Open **Install FluffyOS** from the live desktop dock to verify the FluffyOS welcome page. The live shortcut files are also available in the Desktop folder in Dolphin. Use a new empty virtual disk for an installation test.

Run `sh tools/smoke-desktop-widgets.sh --live-shortcuts` on the default live layout at 1920 × 1080 to check the installer pin and the three supplied shortcuts. Shrink to 800 × 600 at 125% scale and verify that the dock still opens the installer and the desktop cards can scroll to **Desktop help**.

For the compact installer check, set a disposable VM to 800 × 600 at 125% scaling with a blank virtual target. Select Deutsch on Welcome and step through Standort, Tastatur and Anpassen. Scroll each page and confirm Back, Next and Cancel stay visible. Recheck the same steps in English at 1280 × 800.

For guided **Erase disk**, the image builder configures ext4 with optional LUKS2. Verify both choices on disposable disks. Record Secure Boot, physical hardware, installation and recovery results independently in the [acceptance checks](test-matrix.md).

Run `sudo bash tools/collect-image-inventory.sh "$output" /path/to/new-inventory` in the build VM to collect the exact ISO's package and Snap inventories. `licenses.tsv` maps each Debian package to its copyright notice by SHA-256 and lists the license expressions declared in DEP-5 notices. `license-notices.tar.gz` contains the original notice bytes under `copyright/<sha256>` and the image's shared license texts under `common-licenses/`. Use the full notice to review free-form entries and the terms that apply to particular files. Snap licensing is reviewed separately. [Debian copyright format](https://www.debian.org/doc/packaging-manuals/copyright-format/1.0/)
