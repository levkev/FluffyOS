# Dev67 internal engineering handoff

Use this build for internal review only. Start in `D:/FluffyOS-dev/release-review/dev67/`. The [candidate record](internal-candidate.md#dev67-image) covers the exact ISO. The [acceptance table](release-acceptance.md) distinguishes checks on other builds and open hardware tests.

Read the [known issues and recovery routes](dev67-known-issues.md) before starting a test.

## Verify the files

From the repository root, run this check in MSYS2 with the original D drive layout. On Linux, substitute the path to the copied `release-review` directory and preserve its sibling directories.

```sh
bash tools/verify-dev67-handoff.sh /d/FluffyOS-dev/release-review
```

The [checksum list](../config/dev67-evidence.sha256) pins the original handoff manifest and 38 companion manifests. The command checks those manifests first, then verifies their 4,813 entries relative to each manifest. Some entries overlap. Keep the referenced files in `downloads/` and `work/dev67-integration-337/` alongside the review tree. Investigate any mismatch before using the evidence.

The [memory comparison](https://github.com/levkev/FluffyOS/issues/84#issuecomment-7664644919) in `dev67-pss84/` uses the original VM samples. Median total process PSS was 123.27 MiB lower on Fluffy Neon than on stock Kubuntu. Discover’s notifier and PackageKit together used 130.76 MiB less in those runs. Treat the apparent saving cautiously. For a repeat, match the package refresh state and Plasma and Mesa versions, and keep both services enabled.

Five companion manifests cover the [Mozilla source and notice review](https://github.com/levkev/FluffyOS/issues/293), including the Thunderbird Japanese translation probe, Rust dependency archives, Git objects and notice comparisons. These records do not establish which dependencies the publishers compiled.

The companions also include [upgrade tests](package-upgrades.md#signed-upgrade-to-the-dev67-package-set) and a [combined development build](https://github.com/levkev/FluffyOS/issues/366) outside the shipped image. A successful check covers only the listed files. It provides no release approval or publisher authentication.

| Artifact | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev67-amd64.iso` |
| Image SHA-256 | `777d1d53eeedf9239972d7d999294ee1b3987c96d243817cdf0d91c5e0d5a2bd` |
| Base | `../../downloads/kubuntu-26.04.1/kubuntu-26.04.1-desktop-amd64.iso` |
| Base SHA-256 | `831e4d4bb85098339ba43d3502cd6619b27e76daf37246a084cd68a6413090b8` |
| Image build inputs | `FluffyOS-0.1.0-dev67-amd64.iso.inputs.txt` |
| Installed content and notices | `filesystem.manifest`, `packages.tsv`, `snaps.tsv`, `licenses.tsv`, `license-notices.tar.gz`, `snap-licenses.tsv` |

From a Linux or MSYS2 shell in the dev67 directory, run the following check. Keep the relative paths intact. The manifest also references the base ISO, shared packages and `../dev66/handoff.sha256`.

```sh
sha256sum --strict --quiet -c handoff.sha256
```

The 2,168-entry snapshot for [#325](https://github.com/levkev/FluffyOS/issues/325) has manifest SHA-256 `f6c9177de126526c3ae4d5331c056a42de312f60bc6449f4a64a9d15ecb67964`. Later evidence additions will change this digest without necessarily changing the image.

The [source inventory update](https://github.com/levkev/FluffyOS/pull/331) brought the manifest to 2,175 entries with SHA-256 `455a5d8bf4210e25ed2458c2a054ce0495a8fabaed7e0c3dacaafd24b1d01a0e`. The ISO digest above is unchanged.

The following companion folders sit beside `dev67/` outside that manifest. Keep their relative paths when moving the review materials.

| Folder | Review |
| --- | --- |
| `dev67-firmware-review/` | Run `python verify.py --image` in this directory with Python 3.11 or later to compare the ISO hash and recorded evidence for 4,227 files, 2,592 link targets and 2,459 notices. [Scope](https://github.com/levkev/FluffyOS/issues/79) |
| `dev67-orca-listening/` | Open `listen.html` locally for a seven-clip review. Record responses before revealing labels. The Gaming Mode clip omits a fragment of earlier speech. [Recording details](https://github.com/levkev/FluffyOS/issues/107) |
| `dev67-hub-startup/` | Read `method.md` alongside the screenshots for the Help search timing and the failed single-Tab trial. [VM measurements](https://github.com/levkev/FluffyOS/issues/335) |

## Installed desktop checks

The six folders below also sit beside `dev67/`. In each folder, run `sha256sum --strict --quiet -c SHA256SUMS` before reviewing the evidence. Together they cover 92 files outside the image manifest.

| Folder | What to check |
| --- | --- |
| `dev67-removal/` | [Return to Breeze](package-upgrades.md#return-a-dev54-installation-to-breeze). After a disk-only cold boot, both user files matched their original hashes. The saved wallpaper is a screenshot of the old desktop. Use `a10-audit.png` to distinguish the active Breeze widgets from the picture. The unprivileged APT check failed to acquire its lock. The privileged retry passed in `a10-apt.png`. |
| `dev67-german/` | Compare the German catalog with the exact package source. The checker matched 566 keys and 569 translated forms. |
| `dev67-r13/` | Compare the same five Hub sections and Bridge in English and German across Neon, Dawn and High Contrast. These 36 initial views used 125% application scaling. |
| `dev67-plasma-language/` | Follow the German sign-in and English restoration at 125% KScreen scaling. The German recovery article opened by keyboard at 1024 × 640 logical pixels. |
| `dev67-swiss/` | Check Swiss grouping and the US-to-Swiss keyboard switch. At 800 × 600 the two columns scrolled to reveal Power and Desktop Help. |
| `dev67-date-control/` | Compare the same terminal date command on stock Kubuntu and dev67. See the [date workaround](dev67-known-issues.md#what-you-may-see). |

## Additional verification records

For each folder below, compare the output of `sha256sum SHA256SUMS` with the table. Then run `sha256sum --strict --quiet -c SHA256SUMS` in that folder.

| Folder beside `dev67/` | SHA-256 of SHA256SUMS |
| --- | --- |
| `dev67-r06/` | `9fb2c35a9c902111e0911262f9dbcc7a4df8dac7348a3eb47a3d5f2f116eea20` |
| `dev67-usb348/` | `753494432bd1e4d74fc6f4cfd81044088e915db80cc6e465a413540a77f5196f` |
| `dev67-r07/` | `cbda81e8081351fb9a6ef9af4aa6c097b5711ab0eebff005bb4c68c9f8b9c28a` |
| `dev67-sandy/` | `5c48fe983c177f8481b530bdd34d522d39775b13fb78d8f9d5bbd9c7103e2ec7` |
| `dev67-source-index/` | `ccf0870d5f353b2f369f66dad84f3a29c4ed49a3fd10e356bb822f2292e044de` |

### Virtual audio during gameplay

In `dev67-r06/results.txt`, follow playback stream 363 from output A to B and back to A. The same recorder (PID 2439) captured a synthetic microphone signal while KMines ran in Auto mode. Each half-second sample taken after the route settled measured 600 Hz on the input and 900 Hz on the selected output. The last line confirms that the test removed its temporary audio devices and restored the original `auto_null` output.

To repeat the [virtual check](https://github.com/levkev/FluffyOS/issues/345), use a disposable offline Wayland guest with no host audio devices and the same fallback output. In `dev67-r06/`, run `python3 -u audio.py` as the desktop user. Close KMines normally after `ROUTES_PASS` and check for `R06_VIRTUAL_PASS auto_null`. Separate audio clients generated and recorded the signals. The samples leave gaps during switching and do not test voice chat.

#### USB audio removal and reconnect

Follow the two `ATTACH` and `REMOVE` cycles in `dev67-usb348/result.txt`. With KMines running, the test selected the emulated USB output after each connection. Both removals returned playback stream 71 to the backup output automatically. Its output IDs were 64 → 100 → 64 → 157 → 64. All five settled samples measured 750 Hz. Gaming Mode stayed active until KMines closed.

Use the folder README to repeat the [QEMU test](https://github.com/levkev/FluffyOS/issues/348). The tone came from a separate client. The samples cannot show whether playback paused during switching. [Physical device testing](https://github.com/levkev/FluffyOS/issues/346) remains open.

### Gaming Mode

Read `dev67-r07/result.txt` through the final `PASS released` line. The first end marker precedes the KMines and transition checks. The 36 checks include all six directed transitions between Auto, Off and On, first idle and then with one tracked process. The final lists show the tracked count, step number and selected policy (0 Off, 1 Auto, 2 On).

The offline Wayland session used controlled processes for launcher exits and crashes. KMines exercised normal game exit via Alt+F4. Mesa logged two EGL warnings. Signed-in Steam and physical GPU performance remain separate tests. [Run details](https://github.com/levkev/FluffyOS/issues/275#issuecomment-7663207323)

### QXL desktop stability

Compare `dev67-sandy/result.txt` with the [KWin investigation](https://github.com/levkev/FluffyOS/issues/288). The Sandy Bridge model exposed AVX without AVX2. The time-zone prompt briefly showed “Not Responding”. Both cancellations preserved the sampled settings. KWin recorded zero restarts during this run. Other CPU flags also differed between models, so the original crash cause remains open.

### Source records

Run `python verify.py` and `python test.py` in `dev67-source-index/` with Python 3.11 or later. The first command checks 830 files against ten manifests pinned in the [Snap review](dev67-snap-review.md) at commit `a9d5009`. The second exercises six rejection cases in a temporary directory. Source completeness and redistribution approval remain open.

## Rebuild in a disposable Kubuntu guest

Each source archive is named `source-<commit>.tar`. Extract each into its own directory.

| Source | Commit |
| --- | --- |
| Image recipe | `500a73a8f7e41affffa4171ceefa0d937d92d3f0` |
| Nine FluffyOS packages at `0.1.0~dev65` | `b2ba5c2783b73c350876542fc118db54e8db105c` |
| Four Calamares packages at `3.3.14-0ubuntu25+fluffyos5` | `40d9334d7ecf6d91b690713c6892d1bfd2067719` |

1. Verify the base against the [base manifest](../config/base-manifest.json). Use the [package instructions](../README.md#build-local-debian-packages) and [live image guide](live-image.md) with the archived sources. Retained upstream files and patches are under `corresponding-source/`.
2. To reuse the original inputs, collect only the 293 files ending in `.deb` listed by `handoff.sha256` into an empty package directory. The manifest lists 16 in `packages/`, 17 in `../dev45/packages/`, 245 in `../dev50/steam-inputs/`, three in `../dev52/software-properties-packages/` and 12 in `../dev56/packages/`. All names and hashes matched the image input list.
3. Run the archived image recipe with the verified base, package directory and a fresh output path. Compare its input list with the original. Use `verification/build-image.sh`, `verification/iso-build.log` and `verification/verify-media.sh` as records of the original VM layout and checks. Qualify the rebuilt media separately.

## Screenshots from installed dev67 sessions

The paths below are relative to `verification/`. These are actual VM screenshots. The customized layout comes from the [profile and upgrade test](https://github.com/levkev/FluffyOS/issues/286).

| View | Screenshot |
| --- | --- |
| Default Fluffy Neon at 1280 × 800 | `desktop-views/neon.png` |
| Forest Green night wallpaper, solid cards and left dock | `appearance/custom-desktop.png` |
| Opaque Fluffy High Contrast at 1280 × 800 | `desktop-views/high-contrast.png` |
| Compact high contrast at 800 × 600, before and after scrolling | `desktop-views/compact-hc.png`, `desktop-views/compact-scrolled.png` |
| Offline help search and article | `desktop-views/help-focus.png`, `desktop-views/help-article.png` |
| Fluffy Neon restored at 800 × 600 | `desktop-views/compact-neon.png` |

A fresh overlay of the guided installation booted without networking or installation media. On Plasma Wayland, changing to Fluffy High Contrast made the cards opaque. At 800 × 600, the columns scrolled independently to expose **Power** and **Desktop help**. After clicking the search field and typing “high contrast”, Tab focused the result and Enter opened the offline article. Both colour changes succeeded with Mesa DRI2 warnings. The GPU reading stayed unavailable in this VM.

See the [brand inventory](../config/design-reference-manifest.json), [wallpapers](design/preset-wallpapers.md), [palette schema](../schemas/palette-v1.schema.json) and [theme capabilities](../config/theme-capabilities.json) for the design sources and supported controls.

## Recovery and release limits

- The offline guided ext4 and LUKS2 checks are under `verification/plain-install/` and `verification/encrypted-install/`. The read-only recovery copy is under `verification/safe-recovery/`. Follow the [recovery guide](recovery.md) for readable defaults, retained kernels, file backup and interrupted updates.
- Use the [upgrade and Breeze removal guide](package-upgrades.md) to preserve profiles and preview removal. The dev67 [customization walkthrough](release-acceptance.md#customisation-demonstration) used a test update. The [APT rehearsal](https://github.com/levkev/FluffyOS/issues/323) used temporary keys.
- An open installer window can clip the time zone control after the display shrinks. [Installer retest](https://github.com/levkev/FluffyOS/issues/283), [KWin crashes](https://github.com/levkev/FluffyOS/issues/288) and [idle CPU](https://github.com/levkev/FluffyOS/issues/305) remain tracked separately.
- [Physical hardware](https://github.com/levkev/FluffyOS/issues/55), [native performance](https://github.com/levkev/FluffyOS/issues/84), [signed-in Steam play](https://github.com/levkev/FluffyOS/issues/133) and [screen reader listening](https://github.com/levkev/FluffyOS/issues/107) still need confirmation.
- Review [Snap sources](dev67-snap-review.md), [SDK build inputs](dev67-snap-review.md#sdk-build-tools-and-rust-dependencies) and [distribution terms](distribution-review.md) before any release decision. The handoff provides no authorization to publish.
