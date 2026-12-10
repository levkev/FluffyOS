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
| Expanded palette and card controls | Upgrade dev12 to dev13 in Kubuntu 26.04.1. Apply Ocean with a bottom-to-top gradient, 82% tint and 24 px corners. Check Hub, Navigation and desktop cards in the same Plasma process. Reset the palette, reopen the Hub, undo, and reset only the cards. Apply solid Ember with the gradient off, then restore the stock profile. | Passed in VM |
| Dock placement and thickness | Preview a 67 px right-hand dock, apply it live, and let the confirmation expire. Keep a 73 px bottom dock, restart Plasma, and undo to the initial 54 px bottom dock. Compare the status panel and dock widget inventory at each step. | Passed in VM |
| Reduced motion | Preview without a write, apply from the packaged Hub, see Instant in Plasma Animations, and observe the portal signal and value change from 0 to 1 with the same KWin process. Undo removes the inherited-setting override and publishes 0 again. Tests cover custom values and stale edits. | Passed in VM |
| Wallpaper focal point | Choose a local panorama in Plasma, check the live crops at 1% and 99% horizontal focus, shrink the virtual display from 1280 × 800 to 800 × 600, restart Plasma and restore the centered bundled art. Compare the source file hash before and after. | Passed on one virtual display |
| Display shrink and reconnect | At 800 × 600, scroll Navigation to Power and the desktop cards to Desktop Help. In a two-output VM, move Navigation on the primary, place Assistant first and hide Game Library. Compare primary widget geometry and preferences when the secondary output is added, removed and reconnected. | Passed on virtual outputs |
| Appearance profile round trip | Export a named profile, preview it in a clean config without writing, apply both groups, reopen the Hub and restore stock. Repeat against the live desktop. Tests cover partial imports, stale previews and validation of malformed, oversized and unsupported files. | Passed in VM |
| Native profile portability and recovery | Export the dock, widgets, bundled wallpaper crop and motion, then import into a separate clean Plasma account. Check timed reversion and manual restore, verify retention after logout and a dev20-to-dev20+vm1 package upgrade, and inspect the exported data for local paths and IDs. | Passed in VM |
| Offline help and support report | Disable networking in the VM, search for a recovery topic, check an unmatched query, preview the report and save it locally. Compare the file text with the preview. | Passed in VM |
| Full appearance controls | Palette, material, layout, artwork and profile controls are exercised on their supported surfaces | Pending |
| Launcher setup | Native Steam bootstrap opens and downloads the client. Heroic 2.22.4 and Bottles 67.11 open from the packaged Hub in the Kubuntu test guest. Missing Flatpaks show Setup needed. | Passed |
| Native gaming | SuperTux 0.6.3 starts through the packaged game wrapper, reaches a playable level, and releases the FluffyOS request on exit in the Kubuntu VM. | Passed in VM |
| Gaming policy | On holds a request, Auto follows overlapping scopes and surviving descendants, Off preserves independent GameMode clients, and policy is retained across daemon restart. Missing services are reported as unavailable. | Passed in VM |
| Graphics readiness | Hub reports llvmpipe software Vulkan and GLX in the guest, the 32-bit loader presence, and current display and storage data. | Passed for reporting |
| Installed game library | The shared service discovers installed SuperTux 2 from its desktop entry. Mark it as a favorite, see it in the desktop card, and launch it from the Hub in a tracked scope. Tests cover installed, malformed and incomplete Steam manifests and external libraries. | Passed for the native path and Steam fixtures |
| Proton | Enter Neverball 1.6.0’s first level with the official Windows PE32 build, UMU 1.4.4 and GE-Proton11-17 on Kubuntu 26.04.1. Auto releases the request after the game exits. | Passed in VM |
| Steam store and graphics runtime | Test launch of a real Steam-owned title and its mod flow, verify native 32-bit Vulkan and qualify hardware-specific paths. | Pending |
| Windows file opening | On Kubuntu 26.04.1 with Bottles 67.11, Dolphin opens the packaged Bridge for the test EXE and MSI. Both use temporary read-only file access, and both desktop entries relaunch in their existing bottles. The portable entry keeps working after the original download is moved. | Passed for both fixtures |
| Windows application management | On Kubuntu 26.04.1 with Bottles 67.11, terminate Bridge at the installed-program selection prompt, recover the job in the same bottle, remove and restore the shortcut, and use the Windows uninstaller to remove only the chosen fixture. | Passed for the recovery fixture |
| Multipart Windows installer | An MSI with an external cabinet installs in Bottles 67.11. The invocation receives only the two selected files, read-only. On successful registration, Bridge removes the staged copies and the original files remain. | Passed for the external CAB fixture |
| Store-owned Windows programs | A manifest-backed Steam path is routed to Protontricks, Heroic and Lutris open through the user-selected handoff, and no Bottles job is created. Applying an actual mod to a store-owned game remains pending. | Handoffs verified in VM |
| Updates and recovery | Package update preserves user data, removal and reset return to a usable desktop | Pending |
| High contrast and enlarged keyboard navigation | Apply the packaged Fluffy High Contrast scheme live with Ocean saved, compare the appearance file and restore the saved look by switching back. At 125% scale, Tab to previously off-screen sliders and open Dock settings with Space. Check the generated KDE text, focus and selection colours. | Passed in VM |
| Accessibility | Keyboard navigation, enlarged text, high contrast and English/German layouts are checked | Pending |
| ISO | Verified live image boots, installs to a disposable disk and reboots from that disk | Pending |
| Hardware | Actual GPU, display, controller and audio coverage is recorded for supported profiles | Pending |
| Release | Package inventory, licensing, upgrade instructions and known limitations accompany the candidate | Pending |
