# FluffyOS progress

## Milestone 0 · verified foundation

Complete on 2026-12-09. The verified Kubuntu 26.04.1 image booted through UEFI to its graphical live/install selector under QEMU 11.1.4 with WHPX. The image hash and signer are recorded in the base manifest. The original logo, desktop concept, terminal art and memes are inventoried.

Kubuntu was installed to the virtual disk and cold-booted into Plasma Wayland. The clean backing image is preserved separately from the development overlay. The generated Fluffy Neon KDE colour scheme applied in that overlay and was visually checked in Dolphin.

The Fluffy Hub probe built against Qt 6.10.2 and Kirigami 6.24 and rendered its first frame on Wayland. The virtual GPU emitted EGL warnings, so this run establishes session and rendering compatibility only.

## Milestone 1 · installable desktop

The installable desktop gate passed on 2026-12-09. The first development packages for Fluffy Hub and the Fluffy Neon colour scheme built on Kubuntu and passed install, Wayland launch, colour-scheme application and removal checks. The global theme now applies a centered floating dock and a top-right floating status panel built from native Plasma widgets. The left navigation now opens the Hub, KRunner and Plasma session controls. The right widget contains reorderable System, Game Library and Assistant cards. CPU and RAM use KDE System Statistics and inactive readings expire. The Hub now previews, applies and undoes three independent accents and tinted or solid material across the Hub and the owned desktop cards. The early appearance settings survived a Hub restart and updated the desktop without restarting Plasma. Version 0.1.0~dev6 installed all six desktop packages on a fresh Kubuntu 26.04.1 VM. Applying Fluffy Neon rendered the original cinematic wallpaper, the independent owner-supplied wolf-and-star mark, navigation, native panels and right-side cards at 1280 × 800. The smoke check confirmed the layout and five Hub routes on Wayland. GPU telemetry was unavailable in this virtual guest and is shown as unavailable. GPU sensor selection and hardware qualification remain open.

## Milestone 2 · gaming and Windows apps

The VM delivery gate passed on Kubuntu 26.04.1. Native Steam reached its sign-in screen and Heroic and Bottles opened from the Hub. Fluffy Bridge opened standalone EXE and MSI fixtures from Dolphin, registered and relaunched portable and installed apps, recovered an interrupted job and installed an MSI using its external cabinet. Heroic and Lutris handoffs left their environments with the original launchers.

The shared library discovers real desktop games and reads Steam’s installed-app manifests. SuperTux launched from Fluffy Hub and appeared on the desktop card after it was favorited. The Windows PE32 build of Neverball ran through UMU 1.4.4 and GE-Proton11-17 into its first level. Both game sessions were tracked and the FluffyOS GameMode request ended when the final game exited.

A Steam-owned game and its mod workflow need a signed-in Steam library for verification. The VM exercised software rendering. Native 32-bit Vulkan and physical GPU, controller and display qualification remain in the acceptance matrix.

## Milestone 3 · personalisation and daily use

Fluffy Hub previews four gradient directions or a flat accent, two alternate palettes, and adjustable card opacity and corner radius. Apply updates Fluffy Hub and the desktop cards in the running session. Palette and card resets are independent. A package upgrade from dev12 to dev13 preserved the existing appearance file. In the Kubuntu VM, Ocean with a bottom-to-top gradient, 82% tint and 24 px corners updated all owned cards live, persisted through reopening the Hub and could be restored with Undo. Ember with solid cards and the gradient off applied live, and the same controls restored Fluffy Neon.

The Hub also previews and changes the native FluffyOS dock edge and thickness. In the Kubuntu VM, the 67 px right-edge dock reverted to the bottom at 54 px when the 15-second confirmation expired. A confirmed 73 px bottom dock survived a Plasma restart, and Undo restored the original thickness. The status panel kept its top edge, thickness and widgets.

Fluffy Hub now uses Plasma’s session-wide animation preference. In Kubuntu with Plasma 6.6.6, previewing Reduced motion left the preference unset. Applying it moved the native Animations slider to Instant and published reduced motion through the desktop portal without a KWin restart. Undo removed the override and published the restored preference. The tests also cover the exact restoration of a custom speed and preserving concurrent changes from System Settings.

The packaged FluffyOS Focal Image wallpaper type gives each Plasma desktop a local image and an independently adjustable crop. In the VM, a test panorama showed different regions at 1% and 99% horizontal focus. The latter choice survived a Plasma restart and reframed when the virtual output shrank from 1280 × 800 to 800 × 600. The source image hash stayed the same, and the native settings restored the centered Fluffy Neon City image. The smaller output revealed clipped desktop cards. Responsive widget placement and output removal remain separate checks.

Navigation and desktop cards scroll within their Plasma widget bounds when the display shrinks. A fresh layout shows all three cards at 1280 × 800. At 800 × 600 the lower actions remained reachable, including the native Power prompt and Desktop Help. The primary desktop kept the geometry of a moved Navigation widget, the custom Assistant-first order and the hidden Game Library while a secondary virtual display was added, removed and reconnected.

Fluffy High Contrast is available in Plasma Colours and switches FluffyOS cards to opaque surfaces while it is active. The generated KDE scheme passed the checks for 7:1 text and 3:1 focus and selection contrast. In the Plasma VM, both the Hub and the desktop changed live, and returning to Fluffy Neon restored the Ocean preferences with an identical appearance file. At 125% display scale, Personalise brought newly focused off-screen controls into view, and the dock settings opened by keyboard.

The Hub exports a named, data-only appearance profile, previews an import without editing the current settings and applies the selected palette and card groups. Ocean Round Trip carried three colours, a vertical gradient, 82% tint and 22 px corners into a clean configuration. Restore returned that configuration to stock after reopening the Hub. Import and restore also changed the live Hub, Navigation and desktop cards without restarting Plasma. Portability of native layout, wallpaper and motion is still pending.

Profiles can also include dock placement and size, card order and visibility, bundled wallpaper focus, and Plasma animation speed. In the VM, a native export imported into a separate clean Plasma account and restored its prior stock settings. A timed dock confirmation reverted all selected groups when allowed to expire. A confirmed profile and its recovery checkpoint survived logout and login, and an upgrade from dev20 to a locally versioned verification build. Custom wallpaper images and user paths stay local.

Fluffy Hub Help searches eight bundled topics, including accessibility, game setup, Windows app recovery and desktop recovery. The support-report preview exports the displayed version and display metadata on request. In the VM with NetworkManager disabled, keyword search opened recovery, an unmatched query showed an empty result and the report saved locally.

The dev22 packages include 422 German translations for the Hub, Bridge, Plasma desktop widgets, wallpaper settings and offline guide. In a separate Plasma account, German labels fit at 125% scale, and the lower Navigation and Desktop Help actions were reachable by scrolling at 800 × 600. Searching for `kontrast` opened the German accessibility article. The same session used Swiss number formatting, British date and time formatting, and the existing America/New_York timezone. Switching from the US to the Swiss German keyboard produced the expected QWERTZ keys without changing interface language.

The dev23 packages add Cyber Ice, Sakura Night and Midnight Stealth, each with an original wallpaper and its own editable palette and card material. The live Hub and Plasma cards applied all three, and restoring each brought back the Fluffy Neon appearance. The VM kept its dock, status panel, card order and visibility, motion and KDE colour scheme throughout. An exported Sakura Night profile stored the bundled artwork identifier and focus coordinates. Reimporting only its wallpaper retained the stock palette and card material. The new tinted cards passed the muted-text contrast calculation at their minimum opacity over a white backdrop, with ratios from 4.62:1 to 4.77:1. The solid Midnight Stealth preset measured 6.76:1.

The dev24 Hub previews and tries Classic, Studio and Minimal layouts with timed confirmation. Classic aligns the existing launcher and tasks with the original tray and clock along the bottom. Studio shows a native workspace switcher in the compact top bar, and Minimal hides the FluffyOS desktop widgets while keeping their settings. In the VM, Classic timed out and returned the visible tray to the top-right panel. Studio switched between two workspaces and survived logout and login after confirmation. Reopening the Hub after terminating a Minimal trial restored the previous layout. The unrelated left panel and its applet kept their instance IDs.

The dev25 Hub opens Couch mode from Games, the desktop Game Library card and the Desktop layout dialog. In the VM, keyboard navigation reached all setup actions, the Bluetooth panel reported the absent adapter, the Game Controller panel registered a virtual Xbox 360 button press and the Sound panel switched between two virtual outputs. The packaged button opened the signed-out Steam Big Picture interface, where the virtual controller moved menu focus. Steam’s Power menu returned to the Hub. German labels and the return instructions were checked at 800 × 600 and 125% scale with Fluffy High Contrast. With Steam absent from the Hub’s executable search path, the setup action opened Discover. Physical USB and Bluetooth controller qualification and signed-in Steam coverage remain pending.

The dev26 Hub previews Compact, Comfortable and Spacious density and applies their spacing and control sizes to the live Hub and Plasma navigation and cards. In the VM, applying Compact and Spacious updated the desktop, Undo restored Compact, and an import selected only the Spacious density while keeping the Ocean palette. The direct Fonts route changed KDE’s general font from 10 to 14 points. At 800 × 600 in German with Fluffy High Contrast, navigation labels wrapped, Tab revealed off-screen controls, and the AT-SPI tree reported the expected names and focus order in the Hub and desktop cards.

The dev27 Hub shows card text contrast beside the opacity control and keeps Plasma Colours near the top of Personalise. With Fluffy Neon, lowering opacity from 89% to 82% changed the estimated minimum from 13.04:1 to 10.22:1 before applying. The VM showed the installed desktop cards at 82% over the default artwork and solid white and black images. A deliberately low-contrast system palette triggered a 3.33:1 warning. In German at 800 × 600 with 14-point text, a keyboard adjustment updated the warning and a solid card preview raised the estimate to 4.60:1.

The dev28 Hub applies Subtle, Signature, or Showcase to the live profile header and desktop help card. The VM kept Quiet desktop across a Hub restart and restored Showcase with one action. Exporting while quiet saved Showcase, and importing only the presence restored it while retaining the Ocean palette. Plasma’s desktop configuration matched before and after the presence-only import. In German with enlarged text and Fluffy High Contrast, the keyboard activated Restore my look, and the plain Desktop help button still opened the offline guide during quiet mode.

## Remaining milestones

| Milestone | Scope | Status |
| --- | --- | --- |
| 3 | Personalisation, accessibility and daily use | In progress |
| 4 | Bootable live image, installer and recovery | Planned |
| 5 | Release candidate, licensing, coverage and handoff | Planned |
