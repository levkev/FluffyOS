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
| Desktop | Debian packages install on a clean guest, render the Fluffy Neon layout and preserve working native controls | Pending |
| Early appearance controls | Preview three accents and a solid material, apply to the Hub and desktop cards without restarting Plasma, relaunch the Hub and undo | Passed |
| Full appearance controls | Palette, material, layout, artwork and profile controls are exercised on their supported surfaces | Pending |
| Gaming | Steam starts, native and Proton game tests are recorded, Heroic and Bottles are operational | Pending |
| Windows apps | Known supported portable and installed apps launch from Dolphin and relaunch, with narrow permissions and safe handling of filenames and errors | Pending |
| Updates and recovery | Package update preserves user data, removal and reset return to a usable desktop | Pending |
| Accessibility | Keyboard navigation, enlarged text, high contrast and English/German layouts are checked | Pending |
| ISO | Verified live image boots, installs to a disposable disk and reboots from that disk | Pending |
| Hardware | Actual GPU, display, controller and audio coverage is recorded for supported profiles | Pending |
| Release | Package inventory, licensing, upgrade instructions and known limitations accompany the candidate | Pending |
