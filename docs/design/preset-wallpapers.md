# Appearance preset wallpapers

The three 1920 × 1080 illustrations under `desktop/wallpapers/FluffyOSPresets` were drawn for FluffyOS using scripted gradients, geometry and seeded detail. Cyber Ice shows cyan crystals in a dark blue basin. Sakura Night shows a fox on a ridge under a peach moon and blossom branches. Midnight Stealth uses graphite ridges and restrained highlights. The illustrations use no external images, fonts or models.

To regenerate the WebP files with Python and Pillow, run this command from the repository root.

```sh
python3 tools/render-preset-wallpapers.py desktop/wallpapers/FluffyOSPresets
```

The installed applications use the packaged WebP files. The renderer is only needed for editing or rebuilding the artwork.
