# Appearance preset wallpapers

The project owner supplied the twelve original PNGs in [assets/wallpapers](../../assets/wallpapers). Fluffy Hub offers both images for each preset under **Personalise → Presets and profiles**. The preview shows the selected image before it is applied to the primary display. The wallpaper can be applied independently of the palette and card settings.

| Preset | Wallpaper 1 | Wallpaper 2 |
| --- | --- | --- |
| Fluffy Neon | `bg-fluffy-neon-1.png` | `bg-fluffy-neon-2.png` |
| Cyber Ice | `bg-cyber-ice-3.png` | `bg-cyber-ice-4.png` |
| Sakura Night | `bg-sakura-night-5.png` | `bg-sakura-night-6.png` |
| Midnight Stealth | `bg-midnight-stealth-7.png` | `bg-midnight-stealth-8.png` |
| Light | `bg-light-9.png` | `bg-light-10.png` |
| Forest Green | `bg-foresty-green-11.png` | `bg-foresty-green-12.png` |

The first Fluffy Neon image is the packaged desktop default. Its installed path also serves the login and live chooser. The first Cyber Ice, Sakura Night and Midnight Stealth images use lossless WebP copies at the previous installed paths, so saved Plasma settings and portable profiles continue to resolve. To regenerate one of those copies, run `cwebp -lossless -exact INPUT.png -o OUTPUT.webp`.

The design manifest records the original PNG hashes and the replacement WebP hashes. Public distribution terms remain in the [distribution review](../distribution-review.md).
