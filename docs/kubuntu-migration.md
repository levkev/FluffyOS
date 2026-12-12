# Return from the dev49 image to upstream Plasma

The dev49 image includes rebuilt Plasma Workspace and Welcome packages. Removing the FluffyOS desktop packages restores the Kubuntu greeter and lock screen automatically. Use this procedure to replace the remaining rebuilt Plasma packages with versions from the Ubuntu archive.

1. Back up user files and launcher data. Apply Breeze with its standard layout and remove the nine FluffyOS packages using the [internal handoff](dev48-handoff.md#upgrade-recovery-and-removal). On dev48 media, also follow its manual theme reset. Keep the archive sources and their signing keyring enabled.
2. In Konsole, refresh the signed package indexes and check the available versions. The tested archive published Plasma Workspace `4:6.6.7-0ubuntu0.1` for the twelve rebuilt packages and their companion Plasma Desktop and KWin packages, and Plasma Welcome `6.6.7-0ubuntu0.1` in `resolute-updates`. Use the matching versions available from the signed archive for your installed Kubuntu release. [Plasma Workspace](https://packages.ubuntu.com/resolute-updates/plasma-workspace), [Plasma Welcome](https://packages.ubuntu.com/resolute-updates/plasma-welcome)

   ```sh
   sudo apt-get update --error-on=any
   apt-cache policy plasma-workspace plasma-desktop kwin-wayland plasma-welcome
   apt-cache madison plasma-workspace plasma-desktop kwin-wayland plasma-welcome
   ```

3. Simulate one transaction with the Workspace, Plasma Desktop and KWin packages pinned to the same version. A Workspace-only update left a black desktop after sign-in in the test VM. The example uses the versions verified with dev49. The complete dev49 simulation selected the 13 replacements and 15 matching desktop dependency upgrades. Ubuntu's Welcome package sorts below the rebuilt version, which is why the transaction permits a downgrade. Review the Ubuntu origin, versions and full change list before applying it. If APT proposes removing packages or selecting incompatible versions, stop and resolve the package set first.

   ```sh
   workspace=4:6.6.7-0ubuntu0.1
   welcome=6.6.7-0ubuntu0.1
   set -- "libbatterycontrol6=$workspace" "libkfontinst6=$workspace" \
     "libkfontinstui6=$workspace" "libklipper6=$workspace" \
     "libklookandfeel6=$workspace" "libkmpris6=$workspace" \
     "libkworkspace6-6=$workspace" "libnotificationmanager1=$workspace" \
     "libtaskmanager6=$workspace" "plasma-session-wayland=$workspace" \
     "plasma-workspace=$workspace" "plasma-workspace-data=$workspace" \
     "plasma-desktop=$workspace" "plasma-desktop-data=$workspace" \
     "kwin-wayland=$workspace" "plasma-welcome=$welcome"
   apt-get --simulate install --allow-downgrades --no-remove --no-install-recommends "$@"
   ```

4. In the same shell, apply the reviewed transaction and check the result. Restart after the package and dependency checks pass. Sign in, lock and unlock, and open Dolphin to read a backed-up file.

   ```sh
   sudo apt-get install --allow-downgrades --no-remove --no-install-recommends "$@"
   dpkg --audit
   sudo apt-get check
   dpkg-query -W plasma-workspace plasma-desktop kwin-wayland plasma-welcome kubuntu-desktop
   ```

In the hardware-accelerated dev49 VM, the matched transaction restored the Breeze Wayland desktop after a cold boot. Sign-in, lock and unlock, Dolphin and Kate worked. The test document retained its SHA-256 hash and the Ubuntu source configuration was unchanged. A second VM passed the same transaction with Secure Boot enabled. Its initial cold boot with QEMU virtio-vga reached the greeter, followed by a black screen with KWin graphics errors. The same migrated disk booted with QEMU standard VGA and reached the Breeze Wayland desktop. Sign-in, lock and unlock, and opening the document in Dolphin and Kate passed. The desktop session reported Secure Boot enabled, the expected package versions and the original document checksum.

This migration covers the rebuilt Debian packages. Follow the [theme reset](dev48-handoff.md#restore-the-kubuntu-sign-in-and-boot-themes) if you also want the ISO's independent Plymouth splash reset. Use the standard Ubuntu sources for subsequent updates. [Migration verification](https://github.com/levkev/FluffyOS/issues/163)
