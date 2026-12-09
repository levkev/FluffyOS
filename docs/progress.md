# FluffyOS progress

## Milestone 0 · verified foundation

Complete on 2026-12-09. The verified Kubuntu 26.04.1 image booted through UEFI to its graphical live/install selector under QEMU 11.1.4 with WHPX. The image hash and signer are recorded in the base manifest. The original logo, desktop concept, terminal art and memes are inventoried.

Kubuntu was installed to the virtual disk and cold-booted into Plasma Wayland. The clean backing image is preserved separately from the development overlay. The generated Fluffy Neon KDE colour scheme applied in that overlay and was visually checked in Dolphin.

The Fluffy Hub probe built against Qt 6.10.2 and Kirigami 6.24 and rendered its first frame on Wayland. The virtual GPU emitted EGL warnings, so this run establishes session and rendering compatibility only.

## Milestone 1 · installable desktop

The installable desktop gate passed on 2026-12-09. The first development packages for Fluffy Hub and the Fluffy Neon colour scheme built on Kubuntu and passed install, Wayland launch, colour-scheme application and removal checks. The global theme now applies a centered floating dock and a top-right floating status panel built from native Plasma widgets. The left navigation now opens the Hub, KRunner and Plasma session controls. The right widget contains reorderable System, Game Library and Assistant cards. CPU and RAM use KDE System Statistics and inactive readings expire. The Hub now previews, applies and undoes three independent accents and tinted or solid material across the Hub and the owned desktop cards. The early appearance settings survived a Hub restart and updated the desktop without restarting Plasma. Version 0.1.0~dev6 installed all six desktop packages on a fresh Kubuntu 26.04.1 VM. Applying Fluffy Neon rendered the original cinematic wallpaper, the independent owner-supplied wolf-and-star mark, navigation, native panels and right-side cards at 1280 × 800. The smoke check confirmed the layout and five Hub routes on Wayland. GPU telemetry was unavailable in this virtual guest and is shown as unavailable. GPU sensor selection and hardware qualification remain open.

## Remaining milestones

| Milestone | Scope | Status |
| --- | --- | --- |
| 2 | Steam, Heroic, Bottles and Fluffy Bridge | In progress. Launcher detection and open actions verified. Bridge opens and relaunches the EXE and MSI fixtures on Kubuntu. Gaming readiness and shared GameMode control were exercised with SuperTux and overlapping test sessions. |
| 3 | Personalisation, accessibility and daily use | Planned |
| 4 | Bootable live image, installer and recovery | Planned |
| 5 | Release candidate, licensing, coverage and handoff | Planned |
