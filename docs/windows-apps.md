# Open standalone Windows applications

Install the Fluffy Bridge package and the supported Bottles Flatpak. See the [gaming setup guide](gaming-setup.md) for the Bottles installation command.

- Open a standalone Windows .exe or .msi in Dolphin, or start Fluffy Bridge from the launcher or Fluffy Hub. Dolphin may ask before opening an executable.
- Check the detected type and choose Portable application or Installer for an .exe. A .msi uses the Windows installer flow automatically.
- Confirm the proposed environment and file access. First-time Bottles downloads can take a few minutes. Bridge gives Bottles read access to a managed copy of the selected file and revokes the grant after the program or installer exits.
- For an installer, choose the program returned by Bottles. The resulting desktop launcher keeps using the same Bottles environment. A portable launcher runs its managed copy and survives moving the original download.
- Use Show log to see backend errors. Use Open Bottles for multi-file installers or to manage the environment and its applications. Use the owning launcher for Steam, Heroic and Lutris games.

Compatibility depends on the program and its runner. Bridge does not report compatibility from a file name or assume the installer completed just by opening it.

## Disposable VM check

Install `gcc-mingw-w64-x86-64-posix` and `wixl` in the test guest. Run `sh tools/build-bridge-test-fixtures.sh ~/bridge-fixtures` to build a portable EXE and an MSI with a Start Menu entry. Both launch the same test message box. Open both from Dolphin, then launch their new menu entries through KRunner. Move the original portable EXE away before the second launch and confirm the managed copy still starts. Verify Bottles sees only the copied file during each run with `flatpak documents --columns=id,path,app,permissions com.usebottles.bottles`.
