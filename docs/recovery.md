# Recover a FluffyOS system

This guide is available offline in the installed system and the live session at `/usr/share/fluffyos/recovery.md`.

## Restore a readable desktop

1. Press **Alt+Space**, open **System Settings** and choose **Fluffy High Contrast** or Breeze under **Colours & Themes → Colours**. Increase the font size or display scale if needed.
2. In **Fluffy Hub → Personalise → Appearance profiles**, use **Restore previous profile** when a checkpoint is available. For a single problem, use the individual colour, widget or dock controls.
3. To use standard Plasma styling, choose **Breeze** under **Colours & Themes → Global Theme**. Leave the desktop layout option unchecked to keep your current panels. In Plasma Edit Mode, remove the FluffyOS widgets you want to disable. In **Autostart**, disable any Hub entry you added. Check **Desktop Effects** if an effect caused the problem.
4. If the desktop still does not respond, press **Ctrl+Alt+F3** and sign in to a console. You can run the package and storage checks below there. On a fresh installation, **Ctrl+Alt+F1** returns to the graphical sign-in or session.

## Try a previously installed kernel

Restart and press **Esc** after the firmware screen to reveal GRUB if it is hidden. Under **Advanced options** for the installed system, select the preceding installed kernel's regular entry. Run `uname -r` after signing in and check whether the problem recurs. Keep the working kernel installed during recovery.

## Inspect and back up files from the live image

1. Boot verified FluffyOS media and choose **Try FluffyOS**. Leave the installer closed. In Konsole, identify the installed Linux filesystem and the separate backup device.

   ```sh
   lsblk -o NAME,PATH,SIZE,FSTYPE,LABEL,UUID,MOUNTPOINTS
   ```

2. For a guided, unencrypted ext4 installation, replace `/dev/vdXN` with the ext4 partition you identified. If Dolphin already mounted it, eject that volume in Dolphin first. Leave the EFI partition alone. For guided ext4 inside LUKS2, follow the encrypted steps below. Damaged or unfamiliar filesystems need a layout-specific recovery procedure.

   ```sh
   sudo mkdir -p /mnt/fluffy-recovery
   sudo mount -t ext4 -o ro,noload /dev/vdXN /mnt/fluffy-recovery
   findmnt /mnt/fluffy-recovery
   sudo ls /mnt/fluffy-recovery/home
   ```

3. Inspect the installed system's package log with `sudo less /mnt/fluffy-recovery/var/log/dpkg.log`. To back up files, mount the separate destination in Dolphin and confirm its path. Replace `YOUR_ACCOUNT` and `BACKUP_MOUNT` with the installed account name and the full backup mount path.

   ```sh
   sudo cp -av -- /mnt/fluffy-recovery/home/YOUR_ACCOUNT/Documents "BACKUP_MOUNT/"
   ```

4. Include artwork, game saves and launcher data as needed. Some of those files live in hidden folders outside Documents. Verify that you can read the copy and open the expected files. Close the log viewer and file manager, run `sudo umount /mnt/fluffy-recovery`, then safely remove the backup device.

### Guided ext4 with LUKS2

Use the live session and the disk passphrase for the guided layout with a FAT32 EFI partition, a separate ext4 `/boot`, and an ext4 root inside LUKS2.

1. Use the `lsblk` command above to identify the installed disk and its `crypto_LUKS` partition. Verify the backup device separately. If Dolphin already opened the encrypted partition, close it there before proceeding.
2. Replace `/dev/vdXN` with the identified LUKS partition. Enter the passphrase when prompted. Confirm that the mapping reports type `LUKS2` and mode `readonly`.

   ```sh
   sudo cryptsetup open --type luks --readonly /dev/vdXN fluffy-recovery-root
   sudo cryptsetup status fluffy-recovery-root
   lsblk -o NAME,PATH,FSTYPE,RO,MOUNTPOINTS
   ```

3. Confirm that the mapped filesystem is ext4, then mount it read-only with journal replay disabled. Check that `findmnt` shows `ro` and `norecovery` before copying files.

   ```sh
   sudo mkdir -p /mnt/fluffy-recovery
   sudo mount -t ext4 -o ro,noload /dev/mapper/fluffy-recovery-root /mnt/fluffy-recovery
   findmnt /mnt/fluffy-recovery
   ```

4. Use the log and file-copy steps above. For an individual copied file, run `sudo sha256sum` with the full source path and the full backup path. Both hashes should match. Close applications using the files and unmount the installed filesystem before closing the mapping.

   ```sh
   sudo umount /mnt/fluffy-recovery && sudo cryptsetup close fluffy-recovery-root
   ```

5. Eject the backup volume before disconnecting it.

## Finish an interrupted package update

Run these steps from the installed system after booting a working kernel or opening a console. If Discover, APT or automatic updates hold a lock, wait for the running operation. Identify a stuck process before taking any action, and keep the lock files in place. If a package source is unavailable, restore access or retry when it returns. Keep repository signature checks enabled.

Check for free space and inodes before resuming. With APT idle, `sudo apt clean` can remove cached downloads if the affected filesystem is full.

```sh
df -h / /boot /boot/efi
df -i / /boot
sudo dpkg --audit
sudo dpkg --configure -a
sudo apt-get check
```

If APT reports broken dependencies and the required sources are reachable, review the proposed changes with `sudo apt-get -s --fix-broken install`. If the changes are expected, run `sudo apt-get --fix-broken install` and review the prompt. Finish with `sudo dpkg --audit` and `sudo apt-get check`.

Use file backups and retained kernels with guided ext4. Restore a system snapshot only on a separately qualified layout with a tested restore for the package database, kernel and EFI files. [Debian package manager FAQ](https://wiki.debian.org/Teams/Dpkg/FAQ)
