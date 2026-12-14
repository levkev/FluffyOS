# FluffyOS

FluffyOS is an in-development gaming desktop based on Kubuntu 26.04 LTS and KDE Plasma. Fluffy Neon is the default visual direction. The first target is an x86-64 UEFI PC running the Kubuntu Plasma Wayland session.

See the [master specification](docs/FluffyOS_Master_Prompt.txt), [project progress](docs/progress.md), [baseline decisions](docs/decisions/0001-kubuntu-plasma.md), [acceptance checks](docs/test-matrix.md), and [supplied assets](assets/README.md).

See the [package upgrade verification guide](docs/package-upgrades.md) for saved-state ownership and how to test a local update with a customised profile.

Plasma Welcome opens the Fluffy Hub setup from its FluffyOS page. In the Hub, choose **Continue setup** on Home or **Desktop setup** in Tools. Setup lets you preview appearance, check network and launcher state, and open native settings and offline recovery. Choose **Done** or **Skip setup** to dismiss the Home guidance.

## Build the Fluffy Hub foundation probe

Use a disposable Kubuntu 26.04 VM. Install the development packages in that guest and run these commands from the checkout.

```sh
sudo apt update
sudo apt install build-essential cmake ninja-build qt6-base-dev qt6-declarative-dev libkf6config-dev libflatpak-dev libpolkit-gobject-1-dev pkgconf qml6-module-org-kde-kirigami
cmake -S apps/hub -B build/hub -G Ninja
cmake --build build/hub
QT_QPA_PLATFORM=wayland build/hub/fluffy-hub --smoke-test
```

Run `build/hub/fluffy-hub` in Plasma to open the probe window.

Check the proposed solid-background contrast with `python3 tools/check-palette.py`. Render a native KDE colour scheme with `python3 tools/render-plasma-colors.py > FluffyNeon.colors`.

## Build local Debian packages

Start in a fresh checkout or an extracted source archive in a disposable Kubuntu 26.04 VM. Use an empty parent directory for this build so packages from earlier builds cannot enter the install command. From the source root, ask APT to read the build dependencies from [debian/control](debian/control). This also installs the Qt translation tools required by the full build.

```sh
sudo apt update
sudo apt install build-essential
sudo apt-get build-dep ./
dpkg-checkbuilddeps
dpkg-buildpackage -b -us -uc
```

The build runs the project tests and writes the nine FluffyOS packages into the parent directory. From the same source root, preview the installation and check that the nine FluffyOS packages have matching versions before installing them.

```sh
apt-get --simulate install ../fluffyos-*.deb
sudo apt install ../fluffyos-*.deb
```

In the disposable Plasma session, apply Fluffy Neon with its wallpaper, branding, dock, status panel and desktop widgets. The layout reset replaces the current Plasma panels and desktop widget arrangement.

```sh
plasma-apply-lookandfeel -a org.fluffyos.neon --resetLayout
```

The desktop widget context menu opens the native Plasma settings for card visibility and order. Use desktop Edit Mode to reposition the widget. In the test session, run `sh tools/smoke-desktop-widgets.sh` after applying the layout to check the navigation, cards and seven Hub routes. Apply the stock layout at 1200 × 700 or larger, then add `--default-neon` to also check its wallpaper, primary-screen widgets and native panels. In a fresh session at 800 × 600, add `--compact-startup` to check the left navigation and scrollable cards on the right. On a multi-display guest, repeat the check after display changes settle. The stock check expects the FluffyOS widgets to fit on the primary display without overlapping and leaves room for other widgets on secondary displays.

In Fluffy Hub, open **Personalise** to preview three accents, gradient direction, card material, tinted opacity and corner radius. The Ocean and Ember palettes leave card settings in place. **Reset palette** and **Reset cards** restore their own defaults in the preview. **Apply** updates the Hub and FluffyOS desktop cards, and **Undo last apply** restores the preceding appearance. Use KDE System Settings for the rest of the desktop.

The card opacity control shows the estimated minimum contrast for ordinary text drawn directly on the preview and desktop cards. Tinted cards account for the full range from black to white behind the surface. FluffyOS uses the system text colour when it reaches 4.5:1, then chooses a darker or lighter foreground if needed. Buttons and other controls use Plasma’s own styles.

Use **Interface density** to preview Compact, Comfortable or Spacious spacing and control heights. Apply the choice to Fluffy Hub and the desktop cards. **Reset density** stages Comfortable, and **Plasma font size** opens KDE’s system-wide font settings. Appearance profiles can apply density on its own.

Use **Character presence** to choose Subtle, Signature, or Showcase. Subtle uses a text-only profile header and a plain Desktop Help card. Signature uses your Plasma profile image and the Fluffy Assistant heading. Showcase puts a static Fluffy Neon City portrait in the profile header. **Quiet desktop** temporarily uses Subtle and stays active across restarts. **Restore my look** brings back your saved presence. Presence leaves the wallpaper, widget visibility, palette, layout, and accessibility settings in place. Profiles export the saved presence and offer it as an independent import group.

Under **Personalise → Dock settings**, preview the dock edge and thickness. After applying, choose **Keep change** within 15 seconds or the dock reverts. **Undo last apply** restores the prior dock settings while the Hub is open. For pins and widget positioning, use Plasma Edit Mode.

Under **Personalise → Desktop layout**, preview Fluffy Desktop, Classic, Studio or Minimal. Classic aligns the launcher and tasks with the tray and clock along the bottom, with optional desktop widgets. Studio adds a workspace switcher to the compact top bar. Minimal hides the FluffyOS desktop widgets. Choose **Try layout**, then **Keep changes** within 15 seconds. **Restore previous layout** brings back the saved arrangement. Reopening the Hub recovers an interrupted trial.

Under **Personalise → Motion settings**, preview animation speed, apply Reduced motion or a speed preset, and undo the previous change while the Hub is open. These controls use Plasma’s session-wide animation preference. The **Plasma Animations** button opens System Settings for individual effects.

To change the wallpaper crop, right-click the desktop on the display you want to change, open **Desktop and Wallpaper**, and select **FluffyOS Focal Image**. Choose a local image or the bundled Fluffy Neon City, adjust the focus sliders using the preview, and select **OK**. Use **Center focal point** to reset the crop.

For high contrast, open **Plasma colour schemes** from Personalise and select **Fluffy High Contrast**. The Hub and desktop cards use opaque surfaces and the high-contrast accents while the scheme is active. Select your previous colour scheme to bring back your saved palette and material.

Choose **Fluffy Dawn** in the same panel for warm light surfaces, dark plum text, and berry, violet, and teal accents. It uses light versions of the Ice blue, Plum, and Graphite card tints. The wallpaper, card material, opacity, density, and character presence remain independently adjustable. Switch back to Fluffy Neon to recover your saved accents.

In **Personalise → Appearance profiles**, name and export the applied palette and card settings. Choose a folder and enter a file name in the save dialog. Open a `.fluffyprofile` file with **Import**, preview it, and select which groups to apply. **Restore previous profile** restores those groups even after reopening the Hub. The file is a local JSON document containing appearance settings and version metadata.

In the same dialog, select **Fluffy Neon**, **Cyber Ice**, **Sakura Night**, **Midnight Stealth**, **Light** or **Forest Green**. Choose **Wallpaper 1** or **Wallpaper 2**, then select **Preview preset**. To change only the wallpaper on your primary display, leave only the wallpaper option checked before applying. After applying, refine the result under **Personalise**, including the tint used for cards with light text, or export it under a new profile name.

Fluffy Hub, Fluffy Bridge, the FluffyOS Plasma widgets and wallpaper settings, and the offline guide are available in English and German. Choose the interface language in KDE System Settings under **Region & Language**, then log out and back in. Keyboard layouts, dates, numbers and the timezone use the corresponding system settings independently.

Choose **Include supported Plasma settings** to export dock edge and thickness, desktop card order and visibility, animation speed, and the bundled wallpaper and its focus when active in FluffyOS Focal Image. Imports target the primary display for desktop cards and wallpaper. When an import moves or resizes the dock, choose **Keep changes** within 15 seconds. **Restore previous profile** uses a local checkpoint after reopening the Hub or an interrupted confirmation.

In **Help → About FluffyOS**, compare the installed experience version with the running Hub, base system and Plasma desktop. The branding package supplies `/usr/share/fluffyos/experience-version` independently of the ISO build number. If that record is missing or invalid, the experience version appears as **Unavailable**. The support dates refer to the [Kubuntu desktop](https://kubuntu.org/download/) and [Ubuntu Main](https://ubuntu.com/about/release-cycle). FluffyOS is still in internal testing.

The **Help** tab contains a searchable offline guide and desktop recovery steps. The desktop Assistant card opens the same guide. **Preview support report** shows the system version and display details that the Hub can save as a local text file.

## Use the FluffyOS terminal palette

Run `fluffy-summary` in Konsole for an optional system summary. Select **Fluffy Neon** in the Konsole profile's **Appearance** settings for the coordinated palette. The command reports the installed FluffyOS package version separately from the running base, kernel and desktop. It shows the ANSI artwork at 72 columns or wider and emits plain summary text when redirected.

## Build a live image

See the [live-image build and verification guide](docs/live-image.md).

The [offline recovery guide](docs/recovery.md) covers desktop and boot problems, file backup from the live session, and interrupted updates.

See the [dev67 internal engineering handoff](docs/dev67-handoff.md) for checksums, rebuild inputs, VM screenshots and outstanding qualification.

## Set up game launchers

See the [gaming setup guide](docs/gaming-setup.md) to install and open Steam, Heroic and Bottles.

See [Open standalone Windows applications](docs/windows-apps.md) for Fluffy Bridge.
