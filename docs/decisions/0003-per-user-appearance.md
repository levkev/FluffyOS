# 0003 Keep Fluffy Neon appearance settings per user

The Hub previews three accents and card material locally until the user applies them. Applying changes the Hub gradient, desktop card borders, CPU and RAM chart accents, and the opacity of FluffyOS card surfaces. Native Plasma panels, KDE’s global palette and compositor blur are managed by their own settings.

The appearance store is `fluffyos/appearance.json` under the user’s XDG configuration directory. Version 1 records the preset, sparse overrides, the previous overrides and a revision. The packaged palette supplies defaults. The Hub and Plasma widget processes monitor the same file. Saving uses a lock and an atomic replacement, and stale revisions are rejected. Undo restores the previous overrides and consumes that undo entry. An unreadable or unsupported file is preserved for recovery.

The shared settings test covers persistence, live updates between instances, undo, validation and revision conflicts. The installed packages were also checked on Plasma Wayland with the Hub and widgets running in separate processes.

- [Qt atomic saves](https://doc.qt.io/qt-6/qsavefile.html)
- [Qt filesystem notifications](https://doc.qt.io/qt-6/qfilesystemwatcher.html)
