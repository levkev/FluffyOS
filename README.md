# FluffyOS

FluffyOS is an in-development gaming desktop based on Kubuntu 26.04 LTS and KDE Plasma. Fluffy Neon is the default visual direction. The first target is an x86-64 UEFI PC running the Kubuntu Plasma Wayland session.

See the [master specification](docs/FluffyOS_Master_Prompt.txt), [project progress](docs/progress.md), [baseline decisions](docs/decisions/0001-kubuntu-plasma.md), [acceptance checks](docs/test-matrix.md), and [supplied assets](assets/README.md).

## Build the Fluffy Hub foundation probe

Use a disposable Kubuntu 26.04 VM. Install the development packages in that guest and run these commands from the checkout.

```sh
sudo apt update
sudo apt install build-essential cmake ninja-build qt6-base-dev qt6-declarative-dev qml6-module-org-kde-kirigami
cmake -S apps/hub -B build/hub -G Ninja
cmake --build build/hub
QT_QPA_PLATFORM=wayland build/hub/fluffy-hub --smoke-test
```

Run `build/hub/fluffy-hub` in Plasma to open the probe window.

Check the proposed solid-background contrast with `python3 tools/check-palette.py`. Render a native KDE colour scheme with `python3 tools/render-plasma-colors.py > FluffyNeon.colors`.

## Build local Debian packages

In the Kubuntu development guest, install `debhelper` and `python3` along with the development packages above, then run `dpkg-buildpackage -b -us -uc` from the checkout. The package build runs the palette contrast check and writes the Hub, Plasma theme, and desktop widget packages to the parent directory.

In a disposable Plasma session with those packages installed, apply the default dock, status panel, and desktop widgets with:

```sh
plasma-apply-lookandfeel -a org.fluffyos.neon --resetLayout
```

The desktop widget context menu opens the native Plasma settings for card visibility and order. Use desktop Edit Mode to reposition the widget. In the test session, run `sh tools/smoke-desktop-widgets.sh` after applying the layout to check both containments and the five Hub routes.

Use Fluffy Hub’s **Personalise** tab to preview the three accents and the card material. **Apply** updates the Hub and FluffyOS desktop cards, and **Undo last apply** restores the preceding choices. The underlying KDE appearance remains managed through System Settings.
