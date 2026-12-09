# Acceptance checks

| Area | Evidence needed | Status |
| --- | --- | --- |
| Base image | Valid signed checksum and boot to graphical installer | Passed |
| Installed guest | Kubuntu boots from its virtual disk and the session reports Wayland | Passed |
| Hub foundation | The Qt/Kirigami probe builds and reports its first frame on Wayland | Passed |
| Palette baseline | Palette schema and solid-background contrast checks pass. The generated KDE scheme applies successfully and Dolphin renders the result | Passed |
| Initial packages | Hub and colour scheme build, install, run and remove on the dev guest | Passed |
| Plasma panels | Global theme applies the centered dock and top-right floating tray and clock. Read back both containments from the running shell | Passed |
| Desktop widget routes | Open Hub Games from Navigation, KRunner from Apps, and Plasma’s session prompt from Power | Passed |
| Telemetry freshness | Pause the guest sensor daemon, observe expired CPU and RAM values, resume it and observe fresh values | Passed |
| Desktop card settings | Hide the Game Library and move Assistant above System through the native settings, then retain both choices through a package upgrade | Passed |
| Desktop | All six 0.1.0~dev6 packages install on a new Kubuntu 26.04.1 VM overlay. Fluffy Neon renders the wallpaper, separate brand widget, navigation, cards and native panels at 1280 × 800. The default-layout smoke test checks all five Wayland Hub routes and rejects an invalid route. | Passed |
| Early appearance controls | Preview three accents and a solid material, apply to the Hub and desktop cards without restarting Plasma, relaunch the Hub and undo | Passed |
| Full appearance controls | Palette, material, layout, artwork and profile controls are exercised on their supported surfaces | Pending |
| Launcher setup | Native Steam bootstrap opens and downloads the client. Heroic 2.22.4 and Bottles 67.11 open from the packaged Hub in the Kubuntu test guest. Missing Flatpaks show Setup needed. | Passed |
| Gaming | Native and Proton game launches, graphics readiness, real library entries and effective GameMode state are verified | Pending |
| Windows file opening | On Kubuntu 26.04.1 with Bottles 67.11, Dolphin opens the packaged Bridge for the test EXE and MSI. Both use temporary read-only file access, and both desktop entries relaunch in their existing bottles. The portable entry keeps working after the original download is moved. | Passed for both fixtures |
| Windows application management | On Kubuntu 26.04.1 with Bottles 67.11, terminate Bridge at the installed-program selection prompt, recover the job in the same bottle, remove and restore the shortcut, and use the Windows uninstaller to remove only the chosen fixture. | Passed for the recovery fixture |
| Windows file access and ownership | Verify multi-file permissions and mod installer routing through the owning launcher | Pending |
| Updates and recovery | Package update preserves user data, removal and reset return to a usable desktop | Pending |
| Accessibility | Keyboard navigation, enlarged text, high contrast and English/German layouts are checked | Pending |
| ISO | Verified live image boots, installs to a disposable disk and reboots from that disk | Pending |
| Hardware | Actual GPU, display, controller and audio coverage is recorded for supported profiles | Pending |
| Release | Package inventory, licensing, upgrade instructions and known limitations accompany the candidate | Pending |
