# Open standalone Windows applications

Install the Fluffy Bridge package and the supported Bottles Flatpak. See the [gaming setup guide](gaming-setup.md) for the Bottles installation command.

- Open a standalone Windows .exe or .msi in Dolphin, or start Fluffy Bridge from the launcher or Fluffy Hub. Dolphin may ask before opening an executable.
- Check the detected type and choose Portable application or Installer for an .exe. A .msi uses the Windows installer flow automatically.
- Confirm the proposed environment and file access. First-time Bottles downloads can take a few minutes. For one file, Bridge grants read access through the document portal and revokes it after the program exits. For a multipart program, select its companion files from the same folder. Bridge copies the selected set with the original filenames and grants that Bottles invocation read-only access to the copies.
- For an installer, choose the program returned by Bottles. The resulting desktop launcher keeps using the same Bottles environment. A portable launcher runs its managed copy and survives moving the original download.
- Use **Show log** to see the results of environment creation and the check in Bottles. If setup could not be confirmed, choose **Manage Windows applications → Resume interrupted setup** to continue the saved job. Use **Open Bottles** to manage environments and applications.

Compatibility depends on the program and its runner. Bridge does not report compatibility from a file name or assume the installer completed just by opening it.

## Mods and store-owned games

Use **Choose game launcher** after opening a mod or helper. Bridge also recognises Steam installations from their app manifests and files in the Heroic and Lutris application data directories. Use the owning launcher for games installed at other locations.

- With **Steam**, an installed native Protontricks launcher can open an EXE and ask you to select the Steam game. Otherwise Bridge opens Steam. [Protontricks documentation](https://github.com/Matoking/protontricks#usage)
- With **Heroic**, select the game, then use Wine → Run EXE in Prefix in its settings when supported. [Heroic Wine and Proton guide](https://github.com/Heroic-Games-Launcher/HeroicGamesLauncher/wiki/How-To%3A-Wine-and-Proton)
- With **Lutris**, select the game and use its Wine menu to run an EXE in that prefix when the runner offers the option. [Lutris Wine commands](https://github.com/lutris/lutris/blob/master/lutris/runners/commands/wine.py)

## Manage saved Windows apps

Open **Manage Windows applications** in Fluffy Bridge. The list includes ready launchers and incomplete jobs. Resume an interrupted installer to discover its installed programs or explicitly run the installer again. Bridge uses the saved copy and the original Bottles environment. Close the earlier Windows program before resuming.

**Restore application menu entry** recreates a missing shortcut. **Remove application menu entry** removes the shortcut and retains the job, managed copy, and Bottles environment. Use **Open application files** for the saved portable copy or the installed program folder. For installed programs, **Open Windows uninstaller** opens the environment's Windows uninstall tool. Choose the program there, then remove the desktop shortcut separately if needed.

## Disposable VM check

Install `gcc-mingw-w64-x86-64-posix` and `wixl` in the test guest. Run `sh tools/build-bridge-test-fixtures.sh ~/bridge-fixtures` to build a portable EXE and an MSI with a Start Menu entry. Both launch the same test message box. Open both from Dolphin, then launch their new menu entries through KRunner. Move the original portable EXE away before the second launch and confirm the managed copy still starts. Verify Bottles sees only the copied file during each run with `flatpak documents --columns=id,path,app,permissions com.usebottles.bottles`.

For the multipart check, install `gcab` and run the fixture builder with `--multipart`. Open `BridgeMultipart.msi` and select `BridgePayload.cab` as its companion. The installer must read the external cabinet to install the test program.
