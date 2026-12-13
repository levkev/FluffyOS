# FluffyOS package upgrade verification

Use a disposable Kubuntu VM and keep the base operating system and Plasma versions fixed for this test. Install an older, matching set of local FluffyOS packages and apply Fluffy Neon once. Keep the existing Plasma layout through the upgrade and the subsequent login.

## User state and ownership

| State | Owner and storage |
| --- | --- |
| Accent, card material, density, character presence, and appearance undo | FluffyOS, `$XDG_CONFIG_HOME/fluffyos/appearance.json` |
| Native profile restore checkpoint | Fluffy Hub, `$XDG_CONFIG_HOME/fluffyos/profile-native-restore.json` |
| Dock, panels, widget order and visibility, wallpaper plugin and focus | Plasma, `$XDG_CONFIG_HOME/plasma-org.kde.plasma.desktop-appletsrc`. Hub uses Plasma’s desktop scripting API to apply supported groups. |
| Colour scheme, text, and animation preferences | Plasma and KDE, `$XDG_CONFIG_HOME/kdeglobals` |
| Personal wallpaper and exported `.fluffyprofile` files | User-selected locations. A portable export can include bundled wallpaper settings. Plasma retains local artwork references. |
| Gaming policy, favorites, and recent games | FluffyOS gaming service, `$XDG_CONFIG_HOME/FluffyOS/Gaming.conf` |
| Windows app job records and desktop entries | Fluffy Bridge under `$XDG_DATA_HOME/FluffyOS/Fluffy Bridge/jobs` and `$XDG_DATA_HOME/applications` |
| Windows environments, runners, and game content | Owned by their respective backends. Typical paths include Bottles’ Flatpak data and Steam’s `compatibilitytools.d`. |

The default XDG configuration and data locations are `~/.config` and `~/.local/share`.

Dev25 exports portable profile schema 3. Dev28 exports schema 5 with independent density and character presence groups. Loading a schema 3 file leaves those two preferences at their current values. Upgrading the packages keeps the on-disk appearance settings and adds new defaults when the application reads them.

## Signed upgrade to the dev67 package set

In a disposable Kubuntu development VM, [the signed APT upgrade](https://github.com/levkev/FluffyOS/issues/354) replaced all nine dev61 FluffyOS packages with the dev65 versions shipped in the dev67 ISO. APT added and removed no packages. The test used the replacement signer from the [local rollover rehearsal](signed-repository.md#rehearse-a-planned-signing-key-change).

After a cold boot, Fluffy Hub rendered on Wayland with two Mesa EGL warnings. The panel and widget records matched, including the extra panel (ID 152) and the personal wallpaper with focus coordinates 76 and 38. The running Gaming service reported Off. The hashes of the appearance file, gaming preferences, personal wallpaper and Ubuntu source configuration matched their pre-upgrade values.

For internal review, open `release-review/dev67-upgrade354/` beside the dev67 handoff. Check that `sha256sum SHA256SUMS` reports `69bc6ea4e96fb15543097f14c293f03773e4289331e3c137b4bf5f818b739080`, then run `sha256sum --strict -c SHA256SUMS`. In `compare.tgz`, compare the two boot IDs and package lists before checking `plasma.json` and `files` in each snapshot. Both `motion` records were blank. This run leaves reduced-motion persistence, checkpoint import and Windows shortcut launch unverified.

The initial dev61 warm reboot paused with WHPX exit code 4. The disk check passed and a cold boot succeeded. After the signed upgrade, the isolated guest’s unattended updater held the package lock while trying to reach Ubuntu mirrors. The tester stopped the updater and its HTTP workers after checking that no dpkg process was running. No lock files were removed. The final `dpkg --audit` and `apt-get check` passed. Normal unattended completion remains unverified.

### Reduced motion across cold boots

In a [separate run](https://github.com/levkev/FluffyOS/issues/356), we set `AnimationDurationFactor=0` in the KDE group of `kdeglobals` on dev61. After a cold boot, KDE read back zero and the desktop portal reported `org.freedesktop.appearance reduced-motion` as unsigned integer 1. Both values survived the signed upgrade of all nine packages to dev65 and another cold boot. Hub rendered on Wayland in both sessions with Mesa DRI2 warnings. We masked the daily APT timers in this disposable VM to avoid lock contention, so unattended upgrades remain untested.

In `release-review/dev67-motion-upgrade/`, verify that `sha256sum SHA256SUMS` returns `79cae3deb79b34253dae6e46a7b3627e7f4c3a530d3aa4b693c91f6ddf31eb21`, then run `sha256sum --strict -c SHA256SUMS`. Compare the distinct boot IDs, package versions and motion readings in `before.log` and `after.log`.

### Restore a dock checkpoint after upgrading

In [the profile test](https://github.com/levkev/FluffyOS/issues/358), we exported a schema 5 profile with supported Plasma settings in dev61, moved the dock from the bottom to the left, then imported just the dock and chose **Keep changes**. After the signed upgrade and a cold boot, dev65 still had the confirmed checkpoint. **Restore previous profile** moved panel 127 back to the left and consumed the checkpoint. Importing only the dock from the dev61 export and keeping the change returned it to the bottom.

The top panel and extra panel 152 stayed in place. The personal wallpaper, its focus coordinates (76, 38) and the appearance file stayed unchanged. Both versions use schema 5, so this run does not test missing groups from earlier schemas. The disposable guest had daily APT timers masked.

In `release-review/dev67-profile358/`, check that `sha256sum SHA256SUMS` returns `e7ced8df279ea3d0e72eb31fa3268d3be2fa0f3f8b92efbf2e398accaf4679e9` and run `sha256sum --strict -c SHA256SUMS`. Compare `pre.log` and `post.log` across boots. Check the dock edge and absent checkpoint in `restored.log`. The complete `imported.log` should match `post.log`.

### Launch an existing Windows shortcut

In [the Bridge upgrade test](https://github.com/levkev/FluffyOS/issues/360), `gio launch` opened the existing **Bridge Demo Installer** desktop entry on dev61 and again after the signed upgrade and cold boot into dev65. Each time, Bottles ran the same registered program in the same bottle. We observed a new `BridgeDemo.exe` process and a viewable **Fluffy Bridge Demo** window. The desktop entry, installed executable, Bridge registration and Bottles Flatpak commit matched across boots.

The first dev61 launch exceeded the 45-second observation window in the isolated guest. The same launch displayed the demo after we pointed guest DNS at an unavailable loopback resolver. We used that temporary setting for both comparison runs and masked daily APT timers. This test covers an existing MSI-installed app. Launch times under normal networking remain unmeasured.

In `release-review/dev67-bridge360/`, verify that `sha256sum SHA256SUMS` returns `d02a3fbeb67492fed33e97132dc684eb8e785c0d3464321112e49678f5aa0ab0` and run `sha256sum --strict -c SHA256SUMS`. Compare `pre360.log` and `post360.log` from `probe.sh`. For the initial timeout and subsequent window observation, read `before360.log` and `continued.log` together.

## Reproduce the upgrade check

1. Apply a custom palette and card material. Move the dock, change card order and visibility, and enable reduced motion. Add a separate panel through Plasma and choose a personal wallpaper with a non-centred focal point.
2. Export a profile with **Include supported Plasma settings**. To prepare a restore checkpoint, change the dock to another edge, then import the exported profile and confirm its dock change. Save a favorite and a manual gaming policy. Preserve a working Windows app with a shortcut and a locally installed compatibility tool if those backends are part of the test.
3. Record the installed versions, the relevant native Plasma state, and hashes of the files selected for comparison. Close the Hub and run the package upgrade from the directory containing one complete, matched set of the newer local packages.

   ```sh
   sudo dpkg -i ./fluffyos-*.deb
   sudo dpkg --audit
   ```

4. Boot back into the existing Plasma session. Verify the package versions, open the Hub and compare the native state and file hashes. Verify the game preference from the running service and launch the installed Windows fixture from its existing shortcut.
5. Restore the pre-upgrade profile checkpoint. Confirm that only the recorded groups revert, keeping the extra panel and user wallpaper. Import the old exported profile and select the groups to restore. Confirm that newly introduced groups keep their current settings.

## Return a dev54 installation to Breeze

Export any FluffyOS profiles you want to keep and back up your user files. In Plasma System Settings, apply the **Breeze** global theme and include its desktop layout. Selecting the layout replaces your current arrangement of panels and widgets.

In a terminal, preview the package removal. Continue with the second command only if the list consists of the nine named packages and keeps Kubuntu and Plasma installed.

```sh
set -- fluffyos-branding fluffyos-bridge fluffyos-desktop fluffyos-desktop-widgets \
  fluffyos-gaming fluffyos-hub fluffyos-plasma-theme fluffyos-translations fluffyos-wallpapers
apt-get --simulate remove "$@"
sudo apt-get remove --no-auto-remove "$@"
sudo dpkg --audit
sudo apt-get check
```

On stock dev54 and dev55 installations, this retires the FluffyOS sign-in and lock-screen overrides. Dev55 also removes the image-owned KDE defaults when their contents still match the packaged record. The ISO installs Plymouth boot themes separately. To restore the Kubuntu boot splash as well, select its graphical and text themes and rebuild the installed boot images. Check the current selections first if you have customized Plymouth.

```sh
update-alternatives --query default.plymouth
update-alternatives --query text.plymouth
sudo update-alternatives --set default.plymouth /usr/share/plymouth/themes/kubuntu-logo/kubuntu-logo.plymouth
sudo update-alternatives --set text.plymouth /usr/share/plymouth/themes/kubuntu-text/kubuntu-text.plymouth
sudo update-initramfs -u -k all
```

Reboot after the boot image update finishes. Sign in, open Dolphin, and confirm your files and launcher data are available. The operating system and upstream-managed apps stay installed. [Dev54 recovery and removal evidence](internal-candidate.md#dev54-package-recovery-and-removal)

### Recover a missing Breeze taskbar

If signing in after removal leaves a black desktop or a missing taskbar, keep the Plasma session signed in and press **Ctrl+Alt+F3** to open a text console. Use **Ctrl+Alt+F4** if Plasma is already on that terminal. Sign in there with the same account. Run this command to switch the current Plasma activity to its built-in solid-colour wallpaper. It keeps the panel layout and leaves your image files in place.

```sh
DBUS_SESSION_BUS_ADDRESS="unix:path=/run/user/$(id -u)/bus" \
    qdbus6 org.kde.plasmashell /PlasmaShell org.kde.PlasmaShell.evaluateScript \
    'for (const desktop of desktopsForActivity(currentActivity())) { desktop.wallpaperPlugin = "org.kde.color"; print("Wallpaper plugin " + desktop.wallpaperPlugin + "\n"); }'
```

After the command prints `Wallpaper plugin org.kde.color`, run `loginctl list-sessions` to find the terminal for your graphical session, usually `tty2`. Type `exit` and return to that session, using **Ctrl+Alt+F2** for `tty2`. Check the application launcher and Dolphin, then restart to check that the taskbar returns. In the dev54 VM, the solid-colour desktop and taskbar survived a cold boot. A separate test on the affected profile confirmed that the wallpaper change alone was sufficient. The saved Plasma Shell and KWin display settings matched their original checksums after the change and the cold boot. [Breeze layout recovery](internal-candidate.md#dev54-breeze-layout-recovery)

If the wallpaper change does not restore the taskbar, sign out of Plasma first. Press **Ctrl+Alt+F3** at the greeter and sign in to the text console with the affected account. Run this as that user. It moves the old layout to a backup directory, and Plasma creates a new layout the next time you sign in. Your files stay in place, and the old panel and widget arrangement remains in the backup.

```sh
config_dir=${XDG_CONFIG_HOME:-"$HOME/.config"}
layout="$config_dir/plasma-org.kde.plasma.desktop-appletsrc"
if [ -f "$layout" ] && ! pgrep -u "$(id -u)" -x plasmashell >/dev/null; then
    backup=$(mktemp -d "$config_dir/plasma-layout-backup.XXXXXXXX") &&
        mv -- "$layout" "$backup/" &&
        printf 'Saved the previous layout in %s\n' "$backup"
else
    printf '%s\n' 'Sign out of Plasma before moving an existing layout.'
fi
```

Sign out of the console with `exit` and press **Ctrl+Alt+F1** to return to the greeter. Sign in normally and check the taskbar, application launcher and Dolphin. The reset restored those controls in the dev54 VM, but the taskbar disappeared again after reboot. A new local account on the same installation loaded the standard desktop on its first sign-in and again after reboot. [Breeze layout recovery](internal-candidate.md#dev54-breeze-layout-recovery)
