# FluffyOS internal review builds

## Dev70 image

The internal [#544](https://github.com/levkev/FluffyOS/issues/544) build produced
`FluffyOS-0.1.0-dev70-amd64.iso` (5,611,520,000 bytes) from
`df2ad6e551d001cfcc9d51df76c1bd91916b8360`. Both copies had SHA-256
`19120b8a48bb8fc05d413e8ffc05f25e834594f660917fe8a50333fc9d6e22e6`.

The nine FluffyOS packages changed from dev69. The other 284 package
inputs and Snap inventory were unchanged. Package and licence inventories
matched all 2,459 filesystem manifest entries. The archive contained
1,276 distinct copyright hashes. Distribution review remains open.

All media MD5 entries passed. EFI files and kernel matched the Kubuntu base.
The mounted System card sensor matched the dev70 package byte for byte.
Checks also covered Hub, Bridge, all twelve wallpapers and Calamares ext4
and LUKS2 options. The initrd retained the 95,100,336-byte base and added
a 359,424-byte Plymouth archive. The checker rejected a changed base,
truncation and a modified watermark.

During package setup NetworkManager could not reload connections and
cryptsetup could not resolve the overlay root. Xorriso warned that the
volume ID falls outside ISO 9660 naming rules. Boot, installation and
recovery still need separate confirmation on this ISO.

In `release-review/dev70`, check the SHA-256 of `handoff.sha256` against
`fbf7dcf9c8143a18b2c3dd288740013261189376d82542a2e7bc4ad987f541f8`
and run `sha256sum --strict -c handoff.sha256`. All 34 entries passed.
Keep the sibling dev69 and dev70-packages records. The 293 pinned package
inputs are in `verification/inputs.tar`.

## Dev70 desktop package upgrade

The nine internal `0.1.0~dev70` packages include the [System card fix](https://github.com/levkev/FluffyOS/pull/309).
The build tree matched commit `df2ad6e551d001cfcc9d51df76c1bd91916b8360`.
All 21 package-build tests passed on Kubuntu 26.04. Installed paths and
dependencies matched dev69 after version substitution. The packaged
PercentSensor.qml matched the source and the upgraded guest.

A disposable overlay of the offline dev69 installation accepted all nine
packages. QEMU WHPX paused during reboot with `Unexpected VP exit code 4`
and paused again on resume. A cold start of the same overlay reached
Plasma Wayland. The dpkg audit was empty and apt-get check passed.
Warm reboot remains unverified. The dev69 ISO still contains dev69 packages.

### Dev70 idle comparison

Both runs used four vCPUs, 8 GiB RAM, VirtIO video at 1280 × 800 and
74.99 Hz, 100% scale, visible System card and inactive Auto gaming policy.
After 30 seconds of settling, each run sampled three 60-second intervals
with the session active and unlocked. Values are percentages of one vCPU.

| Package set | Guest samples | Guest median | Plasma Shell median | KWin median | ksystemstats median |
| --- | --- | ---: | ---: | ---: | ---: |
| Dev69 | 1.250, 2.300, 1.150 | 1.250 | 0.550 | 0.283 | 0.067 |
| Dev70 | 0.783, 1.750, 1.083 | 1.083 | 0.267 | 0.117 | 0.067 |

The baseline guest waited longer at login while the builder finished.
The lower medians describe these two runs only. A matched stock comparison
and native measurements remain open under [#305](https://github.com/levkev/FluffyOS/issues/305).

In `release-review/dev70-packages`, verify the SHA-256 of `handoff.sha256`
against `60a00b71d5c3e4e5afa943ac999edde7cafcb47bb87dcc87340f53ae61056f34`
and run `sha256sum --strict -c handoff.sha256`. All 24 entries passed.

## Dev69 image

For [#532](https://github.com/levkev/FluffyOS/issues/532), the internal build produced
`FluffyOS-0.1.0-dev69-amd64.iso` (5,611,520,000 bytes). The builder and the
transferred copy agreed on SHA-256
`54bffafa3927fac1206e367b4efa099bcab115647140a2c49b6174a35a080b1b`.

The source revision was `2fcedc00f609ff7bc37ec7ce44917353823f44d8`.
Of 293 package inputs, only the nine FluffyOS packages changed from dev68.
The installed filesystem manifest changed by those nine versions, and the
Snap inventory matched dev68. The [dev69 seed review](distribution-review.md#dev69-snap-seed)
verified all ten payload pairs and compared 288 archived files. Package and licence inventories each matched
all 2,459 manifest entries. The notice archive matched the 1,276 distinct
copyright hashes. Distribution review remains open.

The media checks covered the MD5 list, EFI loaders and kernel against the
Kubuntu base, the packaged Hub and Bridge binaries and all twelve wallpapers.
Calamares offers ext4 and optional LUKS2. During package setup cryptsetup
could not resolve the builder's overlay device. The final initrd retained
the 95,100,336-byte base and added a 359,424-byte Plymouth archive. The
checker rejected a modified base, truncation and a changed watermark.

In the internal dev69 directory, check `handoff.sha256` against
`ab520d073cb37827e73d15e7dc461ce7bdf20df21cef08b8b1e10c55d12a6b22`
and run `sha256sum --strict -c handoff.sha256`. All 34 entries passed.
Keep the sibling dev68 and dev69-packages directories for their handoff
records. The archived `verification/inputs.tar` contains all 293 packages.
## Dev69 offline installation

The ISO above booted in QEMU with virtual Secure Boot, no NIC and a
blank 40 GiB virtio disk. The live session used a temporary serial console.
Calamares completed the normal guided installation without encryption.
Live shutdown reported a /cdrom unmount failure at the media removal
prompt. Pressing Enter completed poweroff.

With fresh firmware variables and no ISO, the installed disk reached the
branded login screen. Signing in opened Welcome Center and Fluffy Neon
in an active Plasma Wayland session. The guest reported Secure Boot
enabled, integrity lockdown, only loopback, ext4 root on /dev/vda2 and
a FAT EFI partition on /dev/vda1.

All nine FluffyOS packages reported 0.1.0~dev69. Hub, its Flatpak helper,
Bridge and six Hub icons matched the build hashes. The dpkg audit was
empty and apt-get check passed. Calamares and the installer prompt were
absent. System Flatpak had no remotes or installed refs.

Run `sha256sum -c SHA256SUMS` in the sibling `dev69-plain` evidence
directory to verify 19 files. The manifest SHA-256 is
`0575ff20f8e6c1db9e5e8481c0c709b251f55aa8b11ba39643ec84ce105ff657`.

## Dev69 encrypted installation

Using the same ISO in a separate offline QEMU guest, choose Install
FluffyOS, Normal Installation, Erase disk and Encrypt system on a blank
40 GiB virtual disk. Calamares completed the installation. With the ISO
detached and fresh firmware variables, the branded unlock prompt rejected
one incorrect passphrase. The correct passphrase unlocked the disk on
the same boot. Signing in opened Welcome Center on the Fluffy Neon desktop.

The active Wayland session reported virtual Secure Boot and integrity
lockdown. Root was ext4 on an active LUKS2 mapping backed by /dev/vda3.
The EFI partition (/dev/vda1) and separate ext4 boot partition (/dev/vda2)
were outside that mapping. Only loopback was present. All nine dev69
packages, the nine file hashes and the package and Flatpak checks above
passed again.

The sibling `dev69-encrypted` directory contains 18 files verified with
`sha256sum -c SHA256SUMS`. The manifest SHA-256 is
`115e5cdd02679626c469b18ae25940d54a83c624a2f6c33f14ba02090262baf6`.
The two hashes in `recovery-hashes.txt` describe the original test files
before shutdown.

## Dev69 offline recovery

The Safe Graphics live ISO booted with `nomodeset`, a temporary serial
console, virtual Secure Boot and no NIC. QEMU presented the encrypted
40 GiB disk read-only and a separate blank 1 GiB backup disk. The live
desktop reached Welcome Center. Recovery ran through the serial console.

The test opened /dev/vda3 read-only and mounted the ext4 root without
journal replay. It copied `note.txt` and the 1 MiB `sample.bin` to the
ext4 backup. Both copies matched the originals byte for byte before and
after remounting the backup read-only. All six SHA-256 readings matched
the corresponding hashes recorded before the installed guest shut down.

Both mounts and the LUKS mapping closed. Live shutdown again reported a
/cdrom unmount failure at the media removal prompt and finished after Enter.
The entire source qcow2 had the same SHA-256 before boot and after poweroff
(`17b2f341cc4c4bf04ce0204a7409108ab19119b9abf478eeb57eca58683757c3`).

In the sibling `dev69-recovery` directory, `sha256sum -c SHA256SUMS`
checks eight evidence files. The manifest SHA-256 is
`bbd15d8775cd35f39ebadbe296d43f94d5a117fd574b10c8c78a074abdda8cb6`.
Physical firmware testing remains open.

## Dev69 desktop package upgrade

The nine internal `0.1.0~dev69` packages include the [card slider fix](https://github.com/levkev/FluffyOS/pull/529).
The package build used commit
`2fcedc00f609ff7bc37ec7ce44917353823f44d8` and passed all 21 tests.
The package paths, permissions, owners and dependency expressions matched
dev65 after updating the version references.

On a fresh offline overlay of the plain dev68 installation, verify the nine
archives with `sha256sum -c SHA256SUMS` from their directory. Use
`sudo apt-get --no-remove install ./*.deb`. Adding `--no-download` caused
APT to reject the local package path. With networking disabled, APT read
the attached media and upgraded all nine packages. It reported that the
`_apt` account could not read the user mount and used root for that local
file operation. The version query showed dev69 throughout, `dpkg --audit`
printed no findings and `apt-get check` completed.

In German High Contrast with `QT_SCALE_FACTOR=1.25`, scrolling Personalise
over the sliders reached KDE System Settings. Opacity stayed at 89%,
radius at 8 px and Apply stayed disabled. The VM shut down normally.

The internal `dev69-packages/handoff.sha256` has SHA-256
`859ac1d599f9b3432aff98b06f88c22e7f016d3d4f00e50758f188c2c9ee962e`.
Run `sha256sum -c handoff.sha256` in that directory to verify the 26
files, including the source archive, build log, packages and captures.

## Dev68 image

Use `FluffyOS-0.1.0-dev68-amd64.iso` for internal installer review. The image was built from `2580af1295ff2508f18e797f288a9f4ea61d60a9`. Its SHA-256 is `09e736884df0e94ff1e2258dfb90e17422ca8e88057a152f3412df850811350a`.

The [installer record](dev68-installer.md) covers the German resize regression, plain and encrypted offline installs, disk-only Secure Boot, and read-only recovery of two files. The [acceptance table](release-acceptance.md) identifies broader checks performed on earlier builds. Keep this image internal pending distribution review and outstanding acceptance checks.

### Verify the offline review set

Use an MSYS2 Bash shell in `D:/FluffyOS-dev` with the original folder layout. Verify the list itself first. If either check fails, stop and investigate the reported file before using the image.

```sh
printf '%s  %s\n' a879ee11b2395767cdd5a52b8169038f051b302d1a62f762a0b0966ebf2e472a release-review/dev68-review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c release-review/dev68-review.sha256
```

The [372-entry list](https://github.com/levkev/FluffyOS/issues/376) covers these files relative to the project root.

| Location | Files | Contents |
| --- | ---: | --- |
| `release-review/dev68/` | 81 | ISO, four Calamares packages, source, inventory, notices, build records, VM evidence and manifests |
| `release-review/` under dev45, dev50, dev52, dev56 and dev67 | 290 | 289 inherited packages and the dev67 handoff manifest |
| `downloads/kubuntu-26.04.1/` | 1 | Kubuntu 26.04.1 amd64 base ISO |

Keep the shared input folders when moving the review set. The four replacement packages in `dev68/packages/` match the sizes and hashes in `verification/package-inputs.tsv`. The temporary build paths in those four rows are unnecessary for verification. The list pins the dev67 manifest itself. Follow the [dev67 handoff](dev67-handoff.md) separately to check its historical evidence and companion folders.

## Dev67 image

| Item | Evidence |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev67-amd64.iso` |
| SHA-256 | `777d1d53eeedf9239972d7d999294ee1b3987c96d243817cdf0d91c5e0d5a2bd` |
| Image source | `500a73a8f7e41affffa4171ceefa0d937d92d3f0` |
| Calamares package source | `40d9334d7ecf6d91b690713c6892d1bfd2067719` |
| Availability | Internal handoff on D: under `release-review/dev67`. |

The build verified all 293 package inputs. The ISO replaces four Calamares packages with `3.3.14-0ubuntu25+fluffyos5`. All 289 shared inputs match dev66, including the nine FluffyOS application packages and the two German installer-settings packages. The signed boot files and bundled program bytes passed verification, all twelve supplied wallpapers matched pixel for pixel, and the image passed sanitization. The handoff reconciles 2,459 package and licence rows and 1,276 distinct notices. It also includes the Calamares package source archive and the original Ubuntu source descriptors.

The four replacement packages passed the compact German and ordinary English sidebar checks in a Kubuntu fixture. [Sidebar package fix](https://github.com/levkev/FluffyOS/pull/274), [Dev67 qualification](https://github.com/levkev/FluffyOS/issues/275)

### Dev67 offline live session

The exact ISO reached the branded Plasma Wayland desktop with Secure Boot enabled and no network adapter. The live audit matched all four updated Calamares packages, the unchanged Hub and Bridge files and the empty Flatpak configuration.

The English wizard at 1280 × 800 reached Customize. A separate wizard started at 800 × 600 and 125% scaling showed the full German Welcome and Debug labels. The independently scrolling sidebar reached Finish. The Location content scrolled in both directions to expose the time zone control. Back, Next and Cancel stayed in view while navigating through Keyboard and Customize.

A wizard started at ordinary size and then resized to the compact output retained its navigation buttons and sidebar labels, but clipped the right side of the time zone control. The compact page scroll areas are selected at startup. [Display resize follow-up](https://github.com/levkev/FluffyOS/issues/279)

### Dev67 unencrypted installation

The exact dev67 ISO completed all 43 jobs of the guided offline installation on a disposable 40 GiB virtual disk. With the ISO detached and fresh Secure Boot firmware variables, it reached the FluffyOS sign-in screen. The first sign-in session closed after the test switched virtual consoles during startup. After restarting the display manager and repeating sign-in without switching consoles, the audit confirmed an active Plasma Wayland session.

The installed disk had a FAT32 EFI partition and unencrypted ext4 root. Secure Boot and kernel integrity lockdown were enabled. The firmware registered FluffyOS and the fallback boot file matched shim byte for byte. The nine pinned FluffyOS application packages, Hub and Bridge hashes, and six launcher icons matched the verified inputs. APT and dpkg checks passed, the live installer packages were absent, and the system Flatpak scope was empty.

### Dev67 encrypted offline installation

The first encrypted run stopped during filesystem copying after Windows logged repeated USB storage resets on D:. After the host restarted, the full ISO checksum matched. A fresh offline run on a blank 40 GiB virtual disk completed all 44 Calamares jobs. Guided encryption created a 300 MiB FAT32 EFI partition, a 4 GiB ext4 boot partition and an ext4 root inside LUKS2.

The disk booted with the ISO detached and fresh Microsoft-enrolled Secure Boot variables. Plymouth displayed the US keyboard indicator, rejected an incorrect passphrase and accepted the correct one. The installed system reached the FluffyOS greeter and signed into Plasma Wayland.

The audit verified kernel integrity lockdown, the FluffyOS firmware entry and the EFI fallback matching shim. The nine pinned FluffyOS packages, Hub and Bridge executable hashes and all six launcher icons matched the image inputs. APT and dpkg checks passed, the live installer was absent and system Flatpak was empty. Evidence is in the internal handoff under `verification/encrypted-install`. [Dev67 qualification](https://github.com/levkev/FluffyOS/issues/275)

### Dev67 Safe Graphics recovery

The exact dev67 ISO booted offline in Safe Graphics under Secure Boot with kernel integrity lockdown and `nomodeset`. **Try FluffyOS** reached Plasma Wayland, and **Desktop help** opened the Hub's **Recover from a boot problem** topic.

The encrypted dev67 disk was attached read-only. The live session opened LUKS2 read-only, mounted ext4 without journal replay and copied the test user's shell configuration and Plasma layout to a separate blank 1 GiB virtual backup disk. Both copied files matched their original SHA-256 values after the backup was remounted. Both mounts and the mapping closed, and the source disk's full SHA-256 matched before and after recovery.

The internal handoff includes the evidence in `verification/safe-recovery`. All 154 entries in `handoff.sha256` passed verification after the encrypted installation and recovery evidence was added. [Dev67 qualification](https://github.com/levkev/FluffyOS/issues/275)

### Dev67 virtual desktop performance

Clean Kubuntu 26.04.1 and the exact dev67 installation ran sequentially in disposable QEMU 11.1.4 WHPX overlays on an Intel Core Ultra 7 265KF. Each guest used four vCPUs, 8 GiB RAM, no network adapter and VirtIO video at 1280 × 800, 74.99 Hz and 100% scale. Both sessions were active and unlocked on Wayland. Both used Linux `7.0.0-30-generic` and KWin `4:6.6.6-0ubuntu0.1`. Kubuntu used Plasma Workspace `4:6.6.6-0ubuntu0.1` and Mesa `26.0.8-1ubuntu0.3`. Dev67 used Workspace `4:6.6.6-0ubuntu0.1+fluffyos2`, Mesa `26.2.4-1ubuntu1~26.04.1` and the dev65 desktop packages.

Each profile settled for 30 seconds before three 60-second samples. The CPU measurement uses active guest ticks from `/proc/stat` and expresses them as a percentage of one vCPU. Memory is total process proportional set size (PSS) from `/proc/*/smaps_rollup`, which apportions shared pages. Shipped Fluffy Neon used the static wallpaper, translucent cards and normal Plasma motion. The reduced-motion run used the same wallpaper with opaque High Contrast cards and a zero Plasma animation factor.

| Profile | Guest CPU samples (% of one vCPU) | Median CPU (%) | Guest PSS samples (MiB) | Median PSS (MiB) |
| --- | --- | ---: | --- | ---: |
| Stock Kubuntu | 0.22, 12.83, 0.20 | 0.22 | 1445.87, 1445.96, 1446.03 | 1445.96 |
| Shipped Fluffy Neon | 1.58, 2.75, 1.70 | 1.70 | 1317.82, 1322.69, 1323.79 | 1322.69 |
| Fluffy High Contrast, reduced motion | 1.62, 1.47, 1.67 | 1.62 | 1329.68, 1327.68, 1324.88 | 1327.68 |
| Fluffy Neon with tracked KMines | 0.55, 2.28, 0.43 | 0.55 | 1388.01, 1367.84, 1367.86 | 1367.86 |

| Profile | Plasma Shell PSS (MiB) | KWin PSS (MiB) | Sensor service PSS (MiB) | FluffyOS gaming service PSS (MiB) | KMines PSS (MiB) |
| --- | ---: | ---: | ---: | ---: | ---: |
| Stock Kubuntu | 328.82 | 125.40 | — | — | — |
| Shipped Fluffy Neon | 349.54 | 113.45 | 6.79 | 3.07 | — |
| Fluffy High Contrast, reduced motion | 354.97 | 114.05 | 6.91 | 3.12 | — |
| Fluffy Neon with tracked KMines | 355.55 | 115.46 | 6.87 | 3.11 | 60.98 |

The shipped desktop's median CPU was 1.48 percentage points above stock in this VM run, above the initial 1-point engineering target. Stock reached 12.83% in the second interval. The Discover notifier and PackageKit had combined median PSS of 188.09 MiB in stock and 57.33 MiB under Fluffy Neon. The background-service and package differences limit attribution of the total CPU and memory gaps. [Idle CPU attribution](https://github.com/levkev/FluffyOS/issues/305)

FluffyOS owned GameMode for one tracked KMines process throughout the gaming run. The System card reported that CPU and RAM updates were paused. The D-Bus trace recorded both sensor unsubscriptions when GameMode activated and both subscriptions after the game stopped. The game sat at its initial board. Native GPU utilization, game frame-time and power measurements remain open. Logs, screenshots and the sampler are in the internal handoff under `verification/desktop-performance`. [Native performance qualification](https://github.com/levkev/FluffyOS/issues/84)

#### Dev67 desktop idle CPU attribution

A fresh offline overlay repeated the dev67 Wayland setup at 1280 × 800 and 74.99 Hz. In one sign-in, the System card started in its shipped state, paused when Gaming Mode was forced on without a game, resumed under Auto, stopped when the card was hidden, and resumed when the card was restored. Each phase settled for 18 seconds and ran for 45 seconds. Aggregate CPU came from `/proc/stat`. Per-process CPU came from the user and system tick differences of processes present at both endpoints with the same PID and start time.

| Phase | Guest | Plasma Shell | KWin | Sensor service | KDE Connect |
| --- | ---: | ---: | ---: | ---: | ---: |
| Default before Gaming Mode | 1.64 | 0.67 | 0.31 | 0.09 | 0.36 |
| Gaming Mode on, no game | 0.58 | 0.07 | 0.00 | 0.02 | 0.36 |
| Default before hiding System | 1.55 | 0.67 | 0.36 | 0.09 | 0.36 |
| System card hidden, Gaming Mode inactive | 0.91 | 0.04 | 0.00 | 0.02 | 0.33 |
| Default restored | 1.60 | 0.69 | 0.33 | 0.11 | 0.36 |

Values are percentages of one vCPU. The D-Bus trace confirmed that both sensor subscriptions stopped and resumed in each control. Guest CPU fell in both controls and rose again when the shipped setup returned. Most of the change appeared in Plasma Shell and KWin. The sensor daemon was a smaller contributor. The forced mode also changes GameMode state, while hiding the card changes its layout. These controls point to updating and rendering the System card as a combined cost. An isolated change is still needed to measure the cost of repainting the rings. The logs and screenshots are in the internal handoff under `verification/idle-attribution`. [Idle CPU attribution](https://github.com/levkev/FluffyOS/issues/305)

#### Dev67 System card rendering controls

Two fresh dev67 overlays used the same offline Wayland display and normal Fluffy Neon appearance as the attribution run. Each phase restarted Plasma Shell, settled for 24 seconds and measured 45 seconds with Gaming Mode inactive and the System card visible. The rounding experiment used the same whole percent for the text and arc. The second experiment tested a separate freshness flag that retained expiry, disabled expiry as a diagnostic, and froze the displayed values while leaving the sensors and timer running.

| Phase | Guest | Plasma Shell | KWin | Sensor service |
| --- | ---: | ---: | ---: | ---: |
| Rounding comparison, first baseline | 1.55 | 0.60 | 0.33 | 0.09 |
| Rounding comparison, first rounded-ring run | 1.71 | 0.73 | 0.38 | 0.13 |
| Rounding comparison, second baseline | 1.62 | 0.80 | 0.36 | 0.11 |
| Rounding comparison, second rounded-ring run | 2.62 | 1.04 | 0.49 | 0.13 |
| Freshness comparison, first baseline | 1.58 | 0.78 | 0.33 | 0.07 |
| Separate freshness flag with seven-second expiry | 1.24 | 0.49 | 0.20 | 0.09 |
| Diagnostic without the freshness timer | 1.31 | 0.58 | 0.27 | 0.11 |
| Diagnostic with fixed readings on screen | 2.02 | 0.69 | 0.33 | 0.09 |
| Freshness comparison, final baseline | 6.93 | 0.95 | 5.40 | 0.11 |

Values are percentages of one vCPU. Rounding the rings showed no CPU reduction in either interval. Freezing the display also showed no reduction. A separate freshness flag, with expiry still enabled, measured 1.24% versus 1.58% in the first baseline of its series. Removing expiry measured 1.31%. The final baseline spiked to 6.93%, including 5.40% in KWin. Repeat the freshness comparison and check the timeout and recovery behavior before drawing a release performance conclusion. These are short VM diagnostics using the dev67 guest, with the original source restored in both overlays. Logs, exact QML variants and screenshots are in the internal handoff under `verification/metric-ring-controls`. [Idle CPU attribution](https://github.com/levkev/FluffyOS/issues/305)

#### Dev67 System card freshness verification

A fresh dev67 overlay compared the shipped sensor widget with the separate freshness flag in six 45-second intervals. With the System card visible and Gaming Mode inactive, median guest CPU fell from 2.58% to 1.40% of one vCPU. Median Plasma Shell CPU fell from 1.16% to 0.44%. The third candidate interval reached 5.47%, including 4.53% in KWin. These are VM measurements with an experimental widget change.

In the same overlay, suspending the sensor daemon initially preserved both readings. They cleared after the seven-second expiry and returned when measurements resumed. Gaming Mode cleared the readings, and Auto restored them. The overlay restored the packaged widget after the run. Evidence is in the internal handoff under `verification/sensor-freshness`. [Idle CPU attribution](https://github.com/levkev/FluffyOS/issues/305)

### Dev67 Orca audio

On the verified dev67 installation, a disposable offline QEMU WHPX overlay ran the bundled Orca 50.2 with Speech Dispatcher 0.12.1 and its eSpeak backend. In the English (America) voice, Orca requested labels for the offline guide search and its first recovery result, the controller test, audio device chooser, Steam Big Picture, Gaming Mode and System Monitor. The emulated Intel HDA output recorded PCM clips while each control was focused.

A local English transcription pass without a label prompt recovered the complete labels for Search the offline guide, Test a game controller, Choose an audio device, Open Steam Big Picture and System Monitor. It rendered Restore a usable desktop and Gaming mode imperfectly. The logs include both transcription passes, the matching Orca requests and the focus screenshots under `verification/orca-audio` in the internal handoff. The result covers the tested virtual output and leaves human listening and physical audio open. [Screen-reader qualification](https://github.com/levkev/FluffyOS/issues/107), [Transcription tool](https://github.com/ggml-org/whisper.cpp/releases/tag/b5907)

#### Firefox playback of the listening form

Open `dev67-orca-listening/listen.html` beside the internal handoff. Clip 1 uses the isolated Gaming Mode recording. Play each clip to the end and record what you hear before revealing the requested labels.

In a separate Kubuntu development VM, headless Firefox 154 played each clip to its end from the unchanged page served over loopback. Each PipeWire monitor capture matched its own source most closely among the seven clips when comparing 10 ms RMS envelopes across time offsets. This checks playback and clip order. Human clarity and physical output remain open.

The first automated submission left clarity blank and stopped at the required field. A repeat with synthetic responses verified that submission locked the controls, showed all seven references and focused the results heading. No automated response counts as a listener rating.

The internal archive `orca-playback-107/orca107.tgz` has SHA-256 `153b62769213122989607fbafe7344b6e953775ef59eb08fba84f276eb2cda74`. Extract it in a separate directory and copy the original `listen.html` there. Run `python3 cmp107.py` to inspect each capture's top two matches and `python3 proof107.py` to check the saved rankings and final form result. The two runs produced identical audio files.

## Dev66 image

| Item | Evidence |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev66-amd64.iso` |
| SHA-256 | `a52ac64986666c6c53d23617b97d7ea5c492787521bf1ea0e6e2b04afe2768a1` |
| Image source | `ae34d6e7ffdb646d500b55e2f86a679098695a85` |
| Availability | Internal handoff on D: under `release-review/dev66`. |

The internal image combines the nine verified dev65 application packages with four Calamares packages at `3.3.14-0ubuntu25+fluffyos4` and two common installer settings packages at `1:26.04.12+fluffyos1`. The build verified all 293 package inputs. The installed media manifest differs from dev65 in exactly those six installer versions. The media audit verified the signed EFI and kernel files against the pinned Kubuntu media, the installer binaries and German catalogue against their packages, all twelve supplied wallpapers pixel for pixel and image sanitization. The handoff reconciles 2,459 Debian package and licence rows and 1,276 distinct copyright notices.

### Dev66 offline live session

The exact ISO reached the branded live desktop under Secure Boot without a network adapter. The runtime audit confirmed Plasma Wayland, the six rebuilt installer packages, all nine dev65 packages and the verified Hub and Bridge executable hashes.

The English wizard reached Location, Keyboard and Customize at 1280 × 800. At 800 × 600 and 125% scaling, switching to German translated the welcome title, offline warning and Customize choices. The Location page scrolled while Back, Next and Cancel stayed visible, and both Keyboard and Customize were reachable. The Welcome step text and the trailing edge of the Debug label still clipped in the compact sidebar. Screenshots and runtime output are in `verification/exact-image`. [German localisation](https://github.com/levkev/FluffyOS/pull/268), [Compact navigation](https://github.com/levkev/FluffyOS/pull/270), [Sidebar follow-up](https://github.com/levkev/FluffyOS/issues/273)

The separate `+fluffyos5` installer packages fixed both clipped sidebar labels in a Kubuntu fixture. The full German labels stayed visible through Customize at the same 800 × 600 and 125% settings. English navigation also passed at 1280 × 800. [Sidebar package fix](https://github.com/levkev/FluffyOS/pull/274)

### Dev66 unencrypted offline installation

The exact ISO completed all 43 jobs in the normal guided offline ext4 installation. With the ISO detached and fresh Secure Boot firmware variables, the installed disk reached the FluffyOS greeter and signed in to Plasma Wayland. The running system reported integrity lockdown, a FAT32 EFI partition and unencrypted ext4 root. Firmware registered FluffyOS, and the EFI fallback matched shim byte for byte. All nine application packages, the Hub and Bridge binary hashes, six launcher icons, clean dpkg and APT state and empty system Flatpak state passed verification. The installed audit and screenshots are in `verification/plain-install`.

On that installation, Fluffy Hub listed all six palettes and previewed both Forest Green wallpapers. Applying Wallpaper 2 changed the desktop and card tint. **Restore previous profile** returned the original Fluffy Neon wallpaper and accents. [Wallpaper collection](https://github.com/levkev/FluffyOS/pull/150)

### Dev66 standard-account authorization

A standard account with only its private group exercised the installed desktop offline. Backports, LVFS testing, Discover Software Sources, Fluffy Hub's Additional Drivers entry and Discover's KMines removal requested administrator credentials. Entering the standard account's password failed. Cancelling each prompt preserved the configured APT sources, firmware remotes and sampled package state, and KMines stayed installed.

A scoped, signed local APT fixture supplied an install candidate and an update in Discover. Both actions requested administrator credentials and rejected the standard account's password. After cancellation the install probe was absent, the update probe stayed at version `1.0-1`, and no offline update was prepared.

With the Flathub descriptor staged in the disposable guest, the installed Flatpak helper also requested administrator credentials, rejected the standard account's password and returned a denial after cancellation. The system Flatpak app list stayed empty and the remote configuration hash matched its baseline. The Hub's offline Bottles setup stopped at the remote network preflight.

With virtual networking enabled, Fluffy Hub's Install Bottles action denied the standard account password in two cases. With Flathub configured, the system application install stopped before any app or runtime appeared. With the remote absent, Flathub setup stopped before any remote appeared. Cancelling preserved each baseline and left the Install Bottles action available. Actual driver and firmware writes remain open.

The screenshots and sampled state are in `verification/authorization`. The dev66 handoff contains 194 checksummed entries. [Dev66 authorization](https://github.com/levkev/FluffyOS/issues/277)

### Dev66 encrypted offline installation

The exact ISO completed all 44 jobs of the guided encrypted installation. The disposable disk has a 300 MiB FAT32 EFI partition, a 4 GiB ext4 `/boot` partition and an ext4 root inside LUKS2. The disk booted with the ISO detached and fresh Secure Boot firmware variables. Plymouth showed the US keyboard layout, rejected an incorrect passphrase and accepted the correct one. The installed system signed in to Plasma Wayland. The audit verified the FluffyOS firmware entry, the shim-identical EFI fallback, all nine application packages and clean dpkg and APT state. Screenshots and audit results are in `verification/encrypted-install`.

### Dev66 Safe Graphics recovery

The exact ISO booted offline in Safe Graphics with Secure Boot and `nomodeset`. The encrypted dev66 installation was attached read-only. The recovery session opened its LUKS2 mapping read-only and mounted ext4 without journal replay. It copied the test account's shell and Plasma layout files to a separate 1 GiB backup disk. Both copies retained their source SHA-256 values after the backup disk was remounted. Both mounts and the LUKS mapping closed cleanly. The entire encrypted virtual disk had the same SHA-256 before and after recovery. The evidence is in `verification/safe-recovery`. [Recovery qualification](https://github.com/levkev/FluffyOS/issues/227)

## Dev65 image

| Item | Evidence |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev65-amd64.iso` |
| SHA-256 | `52d69b1f8e1cf2ebbdbb31a706d09ca911922d7e696037fbf69dead6e21c2260` |
| Image and package source | `b2ba5c2783b73c350876542fc118db54e8db105c` |
| Availability | Internal. Media, source, checksums and inventories are staged under `release-review/dev65` on D:. |

Dev65 replaces nine FluffyOS packages and retains the other 282 package inputs from dev62. The audit verified the signed boot files, media checksums, all twelve supplied wallpapers, the Bridge and Hub executables, six launcher icons and image sanitization. The handoff reconciles 2,459 Debian package and licence rows and 1,276 copyright notices.

The exact ISO booted into the branded live session under UEFI Secure Boot with networking disabled. The guest reported Plasma Wayland, all nine dev65 package versions and empty system Flatpak listings. The live Hub and Bridge executable hashes matched the verified package upgrade. The live audit is in `verification/exact-image`. [Dev65 qualification](https://github.com/levkev/FluffyOS/issues/263)

### Dev65 offline installation

Calamares completed a normal offline guided install with a FAT32 EFI partition and an unencrypted ext4 root. With the ISO detached and fresh firmware variables, the virtual disk booted directly to the greeter under Secure Boot. The EFI fallback matched the installed shim byte for byte, and firmware registered a FluffyOS entry. The repeat cold boot used this new entry and reached the greeter automatically. Plasma Wayland started after sign-in. The installed audit verified integrity lockdown, all nine dev65 packages, the Hub and Bridge binary hashes, six launcher icons, empty system Flatpak state and clean dpkg and APT checks. The live installer was absent. The audit and screenshots are in `verification/plain-install`.

The exact live installer displayed the German offline warning and the English version of the same page. The Customize step and part of the German welcome title remained in English, and the Debug button label was truncated. [German installer follow-up](https://github.com/levkev/FluffyOS/issues/267)

### Dev65 encrypted offline installation

The exact ISO completed guided installation with encryption on a blank 40 GiB VirtIO disk while offline. Calamares created a 300 MiB FAT32 EFI partition, a 4 GiB ext4 `/boot` partition and an ext4 root inside LUKS2. The disk-only boot used fresh Microsoft-enrolled firmware variables. Plymouth rejected an incorrect passphrase, kept the US keyboard indicator visible and accepted the correct passphrase. The installed system reached the FluffyOS greeter and signed into Plasma Wayland.

The audit verified Secure Boot, kernel integrity lockdown, the active LUKS2 mapping, all nine dev65 packages, the Hub and Bridge executable hashes, six launcher icon hashes, clean dpkg and APT state and empty system Flatpak state. Firmware registered a FluffyOS boot entry, and the EFI fallback matched the installed shim byte for byte. Screenshots, the installer jobs and the runtime audit are in `verification/encrypted-install`.

### Dev65 Safe Graphics recovery

The exact ISO booted offline using Safe Graphics with Secure Boot and `nomodeset`. The encrypted dev65 installation was attached read-only. The recovery session opened it as a read-only LUKS2 mapping and mounted ext4 without journal replay. It copied the installed account's shell and Plasma layout files to a separate 1 GiB backup disk. Both copies matched their source SHA-256 values and retained them after the backup disk was remounted. Both mounts and the LUKS mapping closed cleanly. The encrypted virtual disk's SHA-256 was identical before and after the run. Evidence is in `verification/safe-recovery`. [Read-only recovery qualification](https://github.com/levkev/FluffyOS/issues/227)

### Dev65 installed desktop accessibility

The fresh installation ran at 1280 × 800 and 125% scaling with German language and 14-point Noto Sans. The left navigation and right cards remained readable over the bright Light, busy Fluffy Neon and dark Midnight Stealth wallpapers. The right column accepted keyboard focus and scrolled to the bottom with End. Tab and Space reached Desktop Help. Fluffy High Contrast made the cards opaque over the busy Neon wallpaper.

The installed Hub displayed the full German motion label and scrolled the native Animations link above its footer. Keyboard Apply set the Plasma animation factor to zero and the desktop portal's `reduced-motion` value to one. The native Animations page showed the speed at **Sofort**. Keyboard Undo restored the inherited Plasma value and cleared the portal flag. Screenshots and the settings audit are in `verification/installed-accessibility`.

### Dev65 installed appearance profiles

Fluffy Hub previewed both supplied Forest Green wallpapers and applied the second to the desktop. A new standard account previewed and imported the exported profile through the native file picker. The Forest Green palette, card tint and bundled wallpaper survived sign-out and sign-in with the same settings hash. Restore returned the stock Fluffy Neon desktop. Screenshots, the exported profile and the settings audit are in `verification/forest-green`. [Wallpaper collection](https://github.com/levkev/FluffyOS/pull/150)

The standard account then applied the three Ocean accents, a bottom-to-top gradient, solid cards and 24 px corners. The colours and material propagated to the desktop cards. Undo removed all overrides and restored the stock appearance. The account reapplied the Ocean accents and solid cards with a flat border and signed out. A new Wayland session retained the desktop appearance and the same settings hash. The audit and screenshots are in `verification/appearance`.

### Dev65 standard-account authorization

An offline Secure Boot overlay of the exact dev65 installation used a fresh Plasma Wayland account with only its private group. The Hub's Additional Drivers action requested administrator credentials. Discover also requested them for a signed local APT update, removal of the inert test package and installation from a local Debian package file. Each prompt rejected the standard account's valid password and could be cancelled. The post-test checks matched the fixture baseline for package versions, the dpkg database, offline-update markers and sampled APT, driver, firmware and system Flatpak state. The checksummed screenshots and state comparison are in `verification/authorization`. [Authorization checks](https://github.com/levkev/FluffyOS/issues/184), [Discover package checks](https://github.com/levkev/FluffyOS/issues/186)

## Dev65 packages

Source commit `b2ba5c2783b73c350876542fc118db54e8db105c` built the nine `0.1.0~dev65` packages and passed all 20 automated tests. An offline VM upgraded the dev62 installation from those checksummed packages. All nine installed versions matched dev65. The dpkg and APT checks passed.

The upgrade retained the German locale, 14-point text, 125% scaling, Fluffy High Contrast and the selected Neon wallpaper. The installed Hub showed the full German animation-speed label. Keyboard navigation brought the native Animations action above the footer. Keyboard Apply set Plasma's animation duration factor to zero and the desktop portal's `reduced-motion` value to one. Keyboard Undo restored the inherited factor and cleared the portal setting. The installed Bridge displayed the German invalid-file message, kept its create action disabled, opened the native file picker by keyboard and returned after Escape. The packages, build log, installed package audit and screenshots are in the checksummed `release-review/dev65-packages` handoff on D:. [Dev65 qualification](https://github.com/levkev/FluffyOS/issues/263)

## Dev62 image

| Item | Evidence |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev62-amd64.iso` |
| SHA-256 | `e2ba1af41ebb14b8f7327033a8835225d7bc4a300077d54b92be4ff024099906` |
| Image source | `55abb36ca3ac262d6172b485a83df616f5d4f396` |
| Package source | `99f84de2b5876ff2236bbdb323ab7f750b7a2b78` |
| Availability | Internal. The ISO, exact sources, checksums and inventories are staged under `release-review/dev62` on D:. |

All 291 Debian package inputs and the installed package and Snap inventories match dev61. The media audit verified checksums, signed EFI and kernel bytes, all twelve wallpapers, the Bridge binary, the six launcher icons and the ext4 and LUKS2 configuration. The handoff reconciles 2,459 Debian package and licence rows and 1,276 notices. The injected writer failure returned status 73 and removed its temporary files. [Guided installer pull request](https://github.com/levkev/FluffyOS/pull/254)

The exact ISO booted offline in a Secure Boot UEFI guest. Guided erase displayed an ext4 plan and optional encryption. The manual partitioning page opened and returned to guided erase without editing the blank test disk. Selecting **Encrypt system** produced a 300 MiB EFI partition, a 4 GiB ext4 `/boot` and a LUKS2 root partition with ext4 inside it. Calamares completed the offline encrypted installation.

With the ISO detached and fresh Secure Boot firmware variables, the installed system rejected an incorrect unlock passphrase and accepted the correct one. Plasma ran under Wayland. The audit found Secure Boot with integrity lockdown, the expected LUKS2 ext4 root, the separate ext4 boot and FAT EFI partitions, and all nine exact project packages. The package database and dependency checks passed. The live installer was absent and system Flatpak listings were empty. The greeter first appeared after switching virtual terminals during the first boot. The repeat cold boot displayed the greeter automatically. Screenshots, the disk inventory and the sanitized audit are in `verification/exact-image` in the internal dev62 handoff.

### Dev62 Bottles runner recovery

A networked overlay of the encrypted dev62 installation ran Bottles 67.11. The first Bridge setup reported a failure after downloading dependencies. **Resume interrupted setup** opened the portable fixture in the existing Soda 11.0-10 environment and registered its launcher. The cause of the first setup failure is tracked separately. [First-setup diagnostics](https://github.com/levkev/FluffyOS/issues/258)

With the Soda environment ready, the test disconnected the guest during the separate Caffe 10.0 runner download. Bottles recorded the download failure and offered retry. The retry installed Caffe after connectivity returned. Three inventories taken before the interruption, after the failure and after the retry matched byte for byte. Each inventory included the existing bottle, the managed Windows application and Bridge record, the original executable and the desktop entry. KRunner then reopened the original app through its saved Soda environment. The screenshots, runner log and checksummed inventories are in `verification/bottles-a08` in the internal dev62 handoff. [Runtime recovery qualification](https://github.com/levkev/FluffyOS/issues/257)

### Dev62 desktop accessibility

In a disposable dev62 installation, Plasma ran at 1280 × 800 and 125% scaling with 14-point Noto Sans and the German locale. Keyboard navigation reached Desktop Help. The bright, dark and busy stock wallpapers were checked with the translucent theme, and Fluffy High Contrast provided opaque surfaces over the busy wallpaper.

The shipped Hub clipped the motion dialog at these settings. A rebuilt Hub let the motion controls scroll and brought keyboard focus into view above the footer. The full German animation-speed label was visible. Keyboard Apply set Plasma's animation duration factor to zero and announced reduced motion through the desktop portal. The native Animations page showed the corresponding setting. Keyboard Undo restored the inherited Plasma setting and cleared the portal value. All 20 automated tests passed, including a smaller-window regression test with the German translation. Screenshots and checksums are in the internal `release-review/motion-accessibility` handoff on D:. [Motion dialog issue](https://github.com/levkev/FluffyOS/issues/261)

## Dev61 image

| Item | Evidence |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev61-amd64.iso` |
| SHA-256 | `354fe6169e3178dc53ca9cdf591b9bda5735f21e837a6b35f0ba26400eda6e47` |
| Image source | `ec17adaeef0661b5b7b6b518393155f97cd8d3ea` |
| Package source | `99f84de2b5876ff2236bbdb323ab7f750b7a2b78` |
| Availability | Internal. The verified media, sources and inventories are staged under `release-review/dev61` on D:. |

Dev61 replaces nine FluffyOS packages and retains the other 282 package inputs from dev59. The media audit verified the signed EFI and kernel bytes, ISO checksums, all twelve wallpapers, the Bridge executable, all six launcher icons and the empty Flatpak repository. The handoff reconciles 2,459 Debian package and licence rows with the image manifest and verifies 1,276 distinct copyright notices. Snap inventories match dev59. [Image qualification](https://github.com/levkev/FluffyOS/issues/251)

The exact dev61 ISO reached the Fluffy Neon desktop in an offline Plasma Wayland VM under Secure Boot. The guest had only a loopback interface. Native Flatpak remotes and applications were empty. Calamares completed the guided offline ext4 install on a blank 40 GiB VirtIO disk. With fresh Microsoft-enrolled firmware variables and the ISO detached, the installed disk cold-booted to the branded greeter and the Fluffy Neon Wayland desktop.

The installed audit confirmed Secure Boot, integrity lockdown, an ext4 root, nine dev61 packages, empty Flatpak listings, removal of the live installer packages and a clean package database. The installed Bridge binary and all six icons matched the verified inputs. The dock opened the Hub, KRunner showed the new icon in its application and window results, and Konsole displayed the supplied ANSI art.

In the same disconnected live session, a temporary entry for the installed KMines executable referenced an unavailable icon. Fluffy Hub displayed a generic icon, identified the entry as a desktop application, and opened KMines from **Play**. After removing the test entry and refreshing, the same search returned no matching games. The Steam library remained unavailable throughout. Screenshots and the captured Calamares configuration are under `verification/exact-image`.

## Dev61 Windows file handling

All 19 checks passed when building the nine dev61 Debian packages from `99f84de`. All packages installed in a disposable Kubuntu 26.04.1 VM with Plasma Wayland and Bottles 67.11. The dependency and package database checks passed.

The native desktop handler opened four portable Windows fixtures with spaces, Unicode, single and double quotes, and leading hyphens in their filenames. Each executable wrote its own marker from inside its new bottle. Bridge saved each portable app and the managed copy matched the source SHA-256. The temporary document exports were gone when the jobs completed.

A separate run canceled the prompt for temporary access to one selected executable. Bridge records, Bottles environments, portal permissions and both the selected and unselected file hashes matched before and after. The fixture's launch marker was absent. The internal packages, checksums, test script and logs are under `release-review/dev61-packages` on D:. [Windows filename pull request](https://github.com/levkev/FluffyOS/pull/250)

## Dev60 launcher icon packages

The nine dev60 Debian packages were built from `8a4b5a43c9097562c55faad826c49ff998339eea`. All 19 automated checks passed. The packages installed in a disposable Kubuntu 26.04.1 VM with a clean package database. The packaged desktop identity PNG matched the supplied original by SHA-256.

In Plasma Wayland, Qt returned the exact installed icon rasters at 16, 24, 32, 48, 64 and 128 px with both Fluffy Neon and Fluffy Dawn. KRunner showed the wolf-and-star for the Hub in Applications and Windows with Breeze Dark and Breeze Light. The running Hub also showed the icon in Plasma's dock at five panel heights from 24 to 80 px. Package and source checksums, screenshots and test logs are staged under `release-review/dev60-packages` on D:. [Launcher icon pull request](https://github.com/levkev/FluffyOS/pull/246)

## Dev59

| Item | Evidence |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev59-amd64.iso` |
| SHA-256 | `a322cbea3bb7bbfaeea7a4bf8624b38d62446d1904c970988cfc42ff93ec667a` |
| Image source | `347a1cc71f6e22431221d78e74705bc9d90557f7` |
| FluffyOS package source | `50b497c26291797952d70d53c21444f931409d4d` |
| Availability | Internal. Image, exact sources, packages and verification are staged under `release-review/dev59` on D:. |

The image uses the qualified dev59 FluffyOS packages, the pinned Ubuntu `libflatpak0` 1.16.6-1 runtime, and 281 package inputs retained from dev57. The media audit verified the checksum records, signed EFI and kernel bytes, GRUB transform, compact installer, all twelve wallpapers pixel for pixel, and the exact Hub and launcher helper. The handoff matches 2,459 Debian package and licence records to the image manifest and includes 1,276 distinct copyright notices. Snap inventories match dev57. [Pull request](https://github.com/levkev/FluffyOS/pull/244), [Image qualification](https://github.com/levkev/FluffyOS/issues/243)

The exact ISO booted with Secure Boot enabled and no virtual network interface. The live chooser opened Fluffy Neon in Plasma Wayland. Both native system Flatpak listing commands completed and returned no remotes, apps or runtimes. Games offered the optional Heroic and Bottles installations. An offline Heroic attempt showed the source connection error and restored the install action.

Calamares completed the offline guided install on a blank 40 GiB VirtIO disk. With the ISO detached and fresh Microsoft-enrolled firmware variables, the installed system cold-booted to the branded greeter and Fluffy Neon on Plasma Wayland. The audit confirmed Secure Boot, integrity lockdown, an ext4 root, all nine dev59 packages, the pinned Flatpak library, a clean package database and removal of the live installer packages. The installed Flatpak remote and application lists were empty. The disk attachment record, screenshots and audit are in `verification/exact-image`.

The same disposable installation then booted with networking. With Flathub configured by the test administrator, a standard account requested Heroic from Games. KDE asked for administrator credentials before any app or runtime data was staged. Canceling restored the install action, preserved the Flatpak configuration and dpkg database hashes, and left the system application list empty. Flathub's existing repository-metadata cache was present throughout the test. The successful authorized installation was verified separately with the dev59 packages.

## Dev57

| Item | Evidence |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev57-amd64.iso` |
| SHA-256 | `1f3c4c0191f6a8e5d378f713f7ea10fddd942ee36788a4d20c621a3f887f6778` |
| Image source | `9d256b39e5b541fed20e6a087507a45d0a929986` |
| FluffyOS desktop packages | `0.1.0~dev57` |
| Availability | Internal. The ISO, exact source, package outputs and verification are under `release-review/dev57` on D:. |

The build retained 281 Debian inputs from dev56. The nine FluffyOS packages are the only installed version changes. The media audit checked the signed EFI and kernel files against the pinned Kubuntu base, all twelve wallpapers pixel for pixel, and the exact Hub executable. The mounted image contained no system Flatpak remotes or apps. The inventory matched 2,458 Debian package and licence records, included 1,276 distinct copyright notices, and matched the dev56 Snap inventory.

All 18 automated tests passed. A separate Kubuntu Plasma guest exercised authorization, cancellation, retry and installation of both launchers from one system Flathub source. Heroic and Bottles opened from Games. Bottles completed its runner setup, and the packaged Fluffy Bridge ran a portable Windows fixture and relaunched it in the saved environment. [Launcher setup](https://github.com/levkev/FluffyOS/pull/236), [Dev57 qualification](https://github.com/levkev/FluffyOS/issues/237)

The exact ISO booted to Fluffy Neon in a QEMU session with Secure Boot firmware and no virtual network interface. Games offered both optional launchers, and an attempted Heroic setup displayed the connection error and restored the install action. The dock opened Calamares, which completed the guided ext4 installation on a blank 40 GiB virtual disk while offline. A disk-only cold boot reached Fluffy Neon in Plasma Wayland. The installed system reported Secure Boot enabled, all nine dev57 packages, a clean dpkg audit and an empty system Flatpak setup. Games still offered both launcher install actions. Screenshots and the virtual disk attachments are recorded under `verification/exact-image`.

### Dev57 launcher authorization and dev58 package follow-up

A networked overlay of the exact installed dev57 disk booted with Secure Boot. A standard Plasma account tried to configure Flathub through the Hub. KDE requested administrator credentials, rejected the standard account's password, and returned to the Hub after cancellation. With Flathub preconfigured by the test administrator, Flatpak refused runtime deployment after staging about 2.4 GiB of temporary data. Neither attempt installed a runtime or app. The Flatpak system configuration and dpkg database matched their respective baselines. The original installed disk retained its SHA-256. [Authorization qualification](https://github.com/levkev/FluffyOS/issues/239), [download staging follow-up](https://github.com/levkev/FluffyOS/issues/241)

The dev58 packages clarify that system-wide launcher setup may require an administrator password and preserve the specific Flatpak error. All 18 tests passed. The guest verified and installed the nine packages from read-only media and passed the APT dependency and dpkg audit checks. Cancelling Bottles setup then displayed the authorization error and restored the install action. The ISO remains dev57. The package outputs and dev58 test evidence are in `release-review/dev58-packages` on D:.

### Dev59 launcher authorization

The dev59 Hub asks PolicyKit for administrator approval before starting the system Flatpak transaction. The clean Kubuntu build produced nine FluffyOS packages and passed all 18 tests. A Secure Boot overlay of the installed dev57 image verified the package hashes from read-only media and passed the APT and dpkg checks after installation. The additional `libflatpak0` runtime comes from Ubuntu (`1.16.6-1`), with package SHA-256 `1a1de26c94ac217a74c2f514d4027477970f083981254d70e29ee7e00b57da26`. Include this dependency in the next internal ISO.

With Flathub configured, a standard Plasma user selected **Install Heroic** and received KDE's administrator prompt while the Flatpak staging directory was still empty. Canceling left zero bytes staged, kept the system Flatpak configuration and dpkg database byte-identical, and restored the install action. Administrator approval changed the Hub status to **Installing from Flathub** and started staging runtime data. Flatpak requested approval again during the slow virtual-machine deployment. After approval, Heroic stable and its Freedesktop 26.08 runtime installed system-wide, and **Open Heroic** launched the app from Games as the standard user. The packages and evidence are in `release-review/dev59-packages` on D:. [Pull request](https://github.com/levkev/FluffyOS/pull/242), [Issue #241](https://github.com/levkev/FluffyOS/issues/241)

## Dev56

| Item | Evidence |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev56-amd64.iso` |
| SHA-256 | `99967e1b46106db9233fbbce4951241704feeab7f97483e027f627df19067a21` |
| Image source | `b58968bea17026a0435725db7d0236086fe7ab25` |
| Plasma Workspace | `4:6.6.6-0ubuntu0.1+fluffyos2` |
| FluffyOS desktop packages | `0.1.0~dev55`, unchanged |
| Availability | Internal. ISO, package outputs, source and verification are under `release-review/dev56` on D:. |

The build retained 278 package inputs from dev55 and rebuilt the twelve Plasma Workspace packages from the pinned Kubuntu source. Those twelve versions are the only installed package changes. The ISO passed the media checks, and its signed EFI and kernel files matched the pinned Kubuntu base. The packaged image-wallpaper QML matched the media byte for byte. The audit also verified all twelve supplied wallpapers, 2,458 Debian package and licence records, 1,276 distinct notices, and unchanged Snap inventories.

The exact dev56 ISO booted offline in QEMU with Secure Boot enabled and no attached installation disk. The live session reached Fluffy Neon, reported the rebuilt workspace data package and opened Fluffy Hub from the desktop navigation in Plasma Wayland.

A disposable copy of the affected dev55 installation installed the exact twelve rebuilt packages after the nine FluffyOS packages had been removed. After a disk-only Secure Boot cold boot, Plasma Wayland rendered the original personal PNG and the original Breeze taskbar on screen 0. The personal PNG and document hashes matched, the FluffyOS system defaults remained retired, and the APT and dpkg checks passed. [Wallpaper startup fix](https://github.com/levkev/FluffyOS/pull/226), [Issue #216](https://github.com/levkev/FluffyOS/issues/216)

### Dev56 clean installation and Breeze removal

The exact dev56 ISO completed an offline guided ext4 installation to a blank 40 GiB VirtIO disk. The installed system booted without the ISO using fresh Microsoft-enrolled OVMF variables. Secure Boot and kernel integrity lockdown were active, Fluffy Neon rendered in Plasma Wayland, and the firmware recreated the signed FluffyOS boot entry. The installed audit verified all nine FluffyOS packages, all twelve rebuilt Plasma Workspace versions and the absence of the live installer packages.

A disposable overlay of that installation switched to Breeze and selected a PNG in the original user's home directory. APT removed exactly the nine FluffyOS packages and retired the system login, lock-screen and image-owned KDE overrides. The test reset Plymouth to Kubuntu and rebuilt the initramfs. A disk-only Secure Boot cold boot returned to the Kubuntu greeter, and the original account displayed the same PNG and the Breeze taskbar on screen 0 in Plasma Wayland. The Application Launcher opened Dolphin to browse the saved PNG and document. Both file hashes and the backing disk hash matched their pre-test values, and the installed package audit and APT dependency check passed. Screenshots and logs are in the internal handoff under `verification/fresh-install-removal`.

### Dev56 Safe Graphics and encrypted recovery

The exact dev56 ISO booted into Safe Graphics under Secure Boot in QEMU with networking disconnected. The running kernel reported `nomodeset` and integrity lockdown. Fluffy Hub opened **Recover from a boot problem** from the desktop Assistant.

The source was the qualified dev54 encrypted installation attached as a read-only virtual disk. The live session opened its LUKS2 root read-only, mounted ext4 with journal replay disabled, and copied a document onto a separate blank 1 GiB virtual disk. The backup matched the original byte for byte, and its SHA-256 still matched after the backup disk was remounted read-only. Both mounts and the LUKS mapping closed. The encrypted source disk hash matched before and after the run. The internal handoff contains the device inventory, screenshots, recovery transcript and hashes under `verification/safe-recovery`. [Recovery qualification](https://github.com/levkev/FluffyOS/issues/227)

### Dev56 guided encrypted installation

The exact dev56 ISO completed an offline guided ext4 installation on a blank 40 GiB VirtIO disk with encryption selected. The installer summary showed a 300 MiB EFI system partition, a separate 4 GiB ext4 boot partition and a 35.71 GiB LUKS2 partition.

The disk-only cold boot used fresh Microsoft-enrolled Secure Boot variables. Plymouth rejected an incorrect passphrase and returned to the focused entry with the unlock instructions, the US keyboard indicator and a readable error at 1280 × 800. The correct passphrase reached the FluffyOS greeter and the new user signed into the Fluffy Neon Wayland desktop. The audit confirmed integrity lockdown, an ext4 root on the LUKS2 mapping, a signed EFI fallback matching the installed shim, all nine FluffyOS packages and all twelve rebuilt Plasma Workspace versions. Live installer packages were absent, and the APT dependency check and dpkg audit passed. The internal handoff contains screenshots and the audit under `verification/encrypted-install`. [Encrypted install qualification](https://github.com/levkev/FluffyOS/issues/229)

In a separate offline QEMU run, the same dev56 ISO booted through the standard entry with Secure Boot, VirtIO graphics and the encrypted installation attached read-only. The desktop Assistant opened the offline recovery article. The live console mounted the LUKS2 root read-only with ext4 journal replay disabled, copied the test document to a separate blank virtual disk and verified the copy after remounting the backup read-only. The source disk and test-document hashes matched the values recorded during the installed audit. The recovery logs and screenshots are under `verification/encrypted-install/read-only-recovery`.

### Dev56 upgrade with a customized desktop

A disposable overlay of the exact dev55 installation started with all nine FluffyOS packages installed. In Plasma Wayland the test set a local Forest Green PNG with a 76% horizontal and 38% vertical focal point, added a bottom-left panel with Show Desktop, favorited KMahjongg and set Gaming Mode to Off.

The offline upgrade verified the SHA-256 of all twelve dev56 Plasma Workspace packages. The APT simulation targeted those twelve packages without removals, and the installed versions and package checks passed. On a disk-only Secure Boot cold boot, the wallpaper and its crop, the native panel and widget IDs, the favorite and the Gaming Mode setting matched the baseline. Dolphin opened the saved document and wallpaper folder, and the custom Show Desktop control hid its window. The document, wallpaper, gaming settings and dev55 backing disk retained their SHA-256 values. The nine FluffyOS package versions and the image-owned KDE defaults remained in place. The internal handoff records the inputs, snapshots and screenshots under `verification/customized-upgrade`. [Upgrade qualification](https://github.com/levkev/FluffyOS/issues/231)

### Dev56 Steam first launch

A network-enabled disposable overlay of the exact dev56 installation booted into Fluffy Neon with Secure Boot enabled. Fluffy Hub detected the Ubuntu Steam launcher and opened it from Games. The first run reached Valve's client updater, which exited with a segmentation fault during the download. Selecting **Open Steam** again from the same Hub session downloaded and verified the updated native client, then reached Valve's sign-in screen without dependency repairs. The run stopped there. Package checks passed and the original offline installation disk retained its SHA-256. Evidence is under `verification/steam-first-launch` in the internal handoff. [First-launch qualification](https://github.com/levkev/FluffyOS/issues/233), [signed-in Steam qualification](https://github.com/levkev/FluffyOS/issues/133)

The fresh image reported **Setup needed** for Heroic and Bottles. Flatpak was present, but the system had no Flatpak remote and the ISO lacked the Discover Flatpak backend. The earlier launcher and Bridge tests used a guest where those apps were already provisioned. [Fresh-image provisioning](https://github.com/levkev/FluffyOS/issues/234)

## Dev55

| Item | Evidence |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev55-amd64.iso` |
| SHA-256 | `165e5a5e0de9b66f6276b539a3054a94e11b0b27de9d844a7762314406b88266` |
| Image source | `61e5c8212671434a979f65532246498ed83bd696` |
| FluffyOS desktop packages | `0.1.0~dev55` |
| Base | Kubuntu 26.04.1 LTS amd64 |
| Availability | Internal. The ISO and handoff are under `release-review/dev55` on D:. |

All 18 package checks passed, including removal with unmodified and edited system defaults. The 281 other Debian inputs and the Snap payloads match dev54. The media verification confirmed the ISO SHA-256 and media MD5, the pinned signed EFI and kernel bytes, the expected GRUB configuration, all twelve supplied wallpapers pixel for pixel, and the compact installer and Steam payloads. The nine rebuilt FluffyOS packages are the only installed version changes. The inventory matches 2,458 Debian package and licence records to the media manifest and includes 1,276 distinct copyright notices.

The exact image contains an executable theme removal hook matching the rebuilt Debian package and a byte-identical record of its image-owned KDE defaults. Two offline Secure Boot live sessions removed the nine FluffyOS packages. APT removed the stock override in one session and preserved a deliberately edited override byte for byte in the other. Both runs preserved the sample document and custom wallpaper. An offline Calamares install completed on a blank 40 GiB virtual disk with guided ext4 partitioning. Two disposable copies booted under Secure Boot with the ISO detached. On the installed system, APT again removed all nine FluffyOS packages in both runs. It removed the stock KDE override, preserved the edited version byte for byte, and kept the sample document and custom wallpaper in both runs. The installed-system audit verified ext4, nine exact package versions, removal of the live installer packages and a clean package database. [Theme cleanup](https://github.com/levkev/FluffyOS/pull/221), [Dev55 qualification](https://github.com/levkev/FluffyOS/issues/223)

### Dev55 Breeze desktop removal

A fresh dev55 installation applied Breeze with its native layout and selected a PNG copied into the user's home directory. The image and bottom taskbar were visible before uninstall. APT removed exactly the nine FluffyOS packages and removed the stock system KDE defaults and their ownership record. The Kubuntu greeter returned after selecting the Kubuntu Plymouth themes and rebuilding the installed initramfs. A disk-only Secure Boot cold boot with every helper disk detached reproduced the black desktop and missing taskbar with the personal PNG selected. Plasma reported the panel on screen −1, the personal PNG and document retained their hashes, and the APT and dpkg checks passed. Switching the affected Wayland session to the built-in solid-colour wallpaper returned the existing panel to screen 0, and the launcher and Dolphin opened. A second disk-only Secure Boot cold boot retained the solid background and the taskbar. The two personal-file checksums still matched. Evidence is under `release-review/dev55/verification/breeze-desktop-removal` on D:. [Recovery guide](package-upgrades.md#recover-a-missing-breeze-taskbar), [Issue #216](https://github.com/levkev/FluffyOS/issues/216)

In a separate dev55 trace overlay, the stock Plasma 6.6.6 image plugin resolved the personal PNG at 1280 × 800. Its native `TransientImage` stayed in `Loading` and the panel remained on screen −1. Changing only that test guest to use Qt Quick’s standard asynchronous `Image` for the static wallpaper brought the same PNG to `Ready` on a disk-only cold boot. The PNG became visible, panel 28 returned to screen 0, and both personal-file checksums matched. A second cold-boot control restored the native renderer and let Plasma finish starting while the image loaded. The taskbar appeared, the native image reached Ready, and the original PNG rendered. Both personal-file checksums matched. The dev55 package and ISO retain their original startup behavior. Traces and diagnostic scripts are under `release-review/dev55/verification/breeze-wallpaper-trace` on D:.

## Dev54

| Item | Evidence |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev54-amd64.iso` |
| SHA-256 | `bfc9f3971203977a0ded3ec6336b74c6ddec3b03029d5451d8a5ff2b2fc750fb` |
| Image source | `678fafd62d29423aa54528a6f63692fb2d1d2f84` |
| FluffyOS desktop packages | `0.1.0~dev53`, unchanged from dev53 |
| Base | Kubuntu 26.04.1 LTS amd64 |
| Availability | Internal. The ISO and handoff are under `release-review/dev54` on D:. |

The four Calamares packages moved to `3.3.14-0ubuntu25+fluffyos2`. The other 286 Debian inputs and the Snap payloads match dev53. Media checks verified the ISO SHA-256 and media MD5, exact signed EFI and kernel bytes, GRUB configuration, sanitization, the compact installer executable and libraries, and all twelve user-supplied wallpapers pixel for pixel. The inventory matches 2,458 Debian package and licence records to the ISO manifest and includes 1,276 distinct notices. [Installer fix](https://github.com/levkev/FluffyOS/pull/209), [image qualification](https://github.com/levkev/FluffyOS/issues/210)

In the exact ISO's offline Plasma Wayland session at 800 × 600 and 125% scaling, the dock opened Calamares. The Welcome warning wrapped, Alt+N advanced the steps, and Tab scrolled Location to the focused control. Back, Next and Cancel stayed visible. The guided installer completed on a blank 40 GiB VirtIO disk with a 300 MiB FAT32 EFI partition and a 39.71 GiB ext4 partition. Larger pages may require horizontal scrolling.

The installation cold-booted to the branded greeter and Plasma Wayland in QEMU TCG from the installed disk, with the ISO detached and fresh Microsoft-enrolled firmware variables. Secure Boot was enabled and kernel lockdown was in integrity mode. All nine FluffyOS packages passed the installed package audit. The four Calamares packages and the live chooser were removed, and the installed dock and Folder View used their installed defaults. The stock desktop composition and all seven Hub routes passed on Wayland. The dependency audit was rerun with the required administrator permission and passed.

### Dev54 encrypted installation and recovery

The exact ISO completed guided encryption offline in QEMU at 800 × 600 and 125% scaling. Calamares planned a 300 MiB FAT32 EFI partition, a separate 4 GiB ext4 boot partition and an encrypted root. With the ISO detached, the 800 × 600 Plymouth prompt rejected an incorrect passphrase and showed the retry message, password field and keyboard layout together. The correct passphrase reached the branded greeter. The installed system reported Secure Boot and integrity lockdown, recreated the FluffyOS EFI entry and verified its signed shim fallback. The audit confirmed a LUKS2-backed ext4 root, all nine FluffyOS packages and a clean package database. [Encrypted qualification](https://github.com/levkev/FluffyOS/issues/212)

In a separate offline Secure Boot session, the exact dev54 ISO booted through Safe Graphics with `nomodeset`. QEMU exposed the installed disk read-only. The recovery test opened its LUKS2 mapping read-only and mounted ext4 with journal replay disabled. A file copied to a separate disk matched the original byte for byte and kept the same SHA-256 after remounting the backup. The source QCOW2 hash was identical before and after recovery, and both virtual disks passed their integrity checks. The install, unlock and recovery evidence is staged under `release-review/dev54/verification/luks` on D:. [Safe Graphics recovery](https://github.com/levkev/FluffyOS/issues/212)

### Dev54 Discover authorization

A signed local APT repository exposed an inert install probe and a single upgrade in a disposable dev54 overlay. From a standard Plasma Wayland account, Discover requested administrator authentication for both operations. The standard user's password was rejected, and each cancellation preserved the probe versions, the dpkg status and the offline-update state. Polkit recorded both denied requests.

In a separate control overlay, administrator authorization installed the first package at `1.0-1` and upgraded the second from `1.0-1` to `1.1-1` through the same Discover flows. The package database and dependency checks passed. The test repository, logs and screenshots are internal QA evidence and the test accounts exist in the disposable overlays. The archived dev50 authorization evidence also passed checksum verification. [Package authorization qualification](https://github.com/levkev/FluffyOS/issues/186)

### Dev54 Plymouth text fallback

The exact dev54 live ISO booted offline in QEMU with Secure Boot firmware. The one-time boot arguments `nomodeset video=efifb:off video=simplefb:off initcall_blacklist=sysfb_init` disabled the graphical renderers while tty1 remained the console. The Plymouth trace showed automatic selection of its 80 × 25 text display and keyboard input handling. The live initramfs linked the text theme to FluffyOS, and the theme bytes matched the repository source.

The encrypted installation booted from its installed kernel and initramfs in a disposable overlay with the ISO detached. With the same renderer restrictions and `console=ttyS0,115200n8`, Plymouth's serial text prompt rejected an incorrect passphrase and accepted the correct one. The guest reached login and reported Secure Boot, integrity lockdown and a LUKS-backed ext4 root. Readability on physical displays remains open. The trace, initramfs audit and sanitized serial transcript are staged on D: under `release-review/dev54/verification/plymouth-text`. [Text fallback qualification](https://github.com/levkev/FluffyOS/issues/112)

### Dev54 package recovery and removal

A disposable overlay of the exact dev54 ext4 installation recovered all nine FluffyOS packages from their unpacked state. Dpkg refused a held frontend lock. APT reported a deliberately unavailable loopback source and refused a wallpaper package download into a 1 MiB cache. The download succeeded and matched the source package byte for byte once adequate space was available. The nine installed versions and both package checks passed after recovery.

After selecting the Breeze layout, APT removed only the nine FluffyOS packages. The original sign-in and lock-screen overrides were removed automatically. Plymouth retained both ISO-installed FluffyOS boot themes until the [documented theme reset](package-upgrades.md#return-a-dev54-installation-to-breeze) selected Kubuntu's default and text themes and rebuilt the initramfs. A cold boot with the ISO and helper disk detached reached the Kubuntu greeter under Secure Boot. Dolphin opened and showed the preserved files in Plasma Wayland. The document, local artwork, launcher and a Bottles-directory fixture retained their SHA-256 hashes. The existing Plasma layout initially left the panel off-screen and the background black. [Breeze layout recovery](#dev54-breeze-layout-recovery) Evidence is under `release-review/dev54/verification/package-recovery` on D:. [Package recovery and removal qualification](https://github.com/levkev/FluffyOS/issues/58)

### Dev54 Breeze layout recovery

A new account on the same post-removal system opened the default wallpaper and visible bottom taskbar in Plasma Wayland. The pinned Kubuntu 26.04.1 live image also showed its wallpaper and taskbar on the same virtual graphics settings. The original account regained its wallpaper and taskbar after its saved Plasma layout was moved aside while signed out. The taskbar opened the application launcher and Dolphin. The original file and its backup had identical SHA-256 values. Plasma reported the desktop and the bottom taskbar on screen 0, and all four user fixture hashes still matched. After reboot and sign-in, the same profile again had a black desktop and reported the panel on screen −1. The layout backup provides a session recovery. Persistence across reboot is still open. Screenshots and logs are staged on D: under `release-review/dev54/verification/breeze-layout-recovery`. This recovery is available in the [package guide](package-upgrades.md#recover-a-missing-breeze-taskbar). [Breeze panel qualification](https://github.com/levkev/FluffyOS/issues/216)

A follow-up boot showed the fresh account retained a visible taskbar on screen 0. In the original account, the panel still reported screen −1 after the ISO's system-wide `/etc/xdg/kdeglobals` was moved aside and the VM rebooted. Its backup matched the exact bytes assembled from the dev54 theme package and the live image default. A separate boot restored that file and signed the original account in through SDDM while a second account ran the serial audit. The original account still reported screen −1 for the panel. All four user-data checksums matched in both runs. The test results are in `release-review/dev54/verification/breeze-reboot-isolation`.

In another offline Secure Boot overlay of the affected dev54 profile, moving aside the Plasma Shell caches left the bottom panel on screen −1. Moving aside the saved Shell and KWin display settings while signed out had the same result. Switching the existing activity to Plasma’s solid-colour wallpaper brought the original bottom panel back on screen 0 without replacing the saved layout. After a power-off and disk-only cold boot, the original account returned to the solid-colour desktop in Plasma Wayland with the bottom panel on screen 0. The application launcher and Dolphin opened, and all four user fixture checksums matched. A second disposable copy reproduced the black desktop and missing taskbar with the saved display settings in place. Changing only the wallpaper restored the same panel on screen 0 and survived a disk-only Secure Boot cold boot. The original Plasma Shell and KWin output configuration hashes and all four user-fixture hashes matched across both boots. Reapplying the valid Cascade PNG with the native Plasma tool kept the existing taskbar visible for the active session but left the background black. The next cold boot with the image selected reproduced the black desktop and the panel on screen −1. A second valid local PNG also left the affected session black. Image-wallpaper startup remains open. Evidence is under `release-review/dev54/verification/breeze-solid-wallpaper` on D:. [Issue #216](https://github.com/levkev/FluffyOS/issues/216)

## Dev53

| Item | Evidence |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev53-amd64.iso` |
| SHA-256 | `288111dcdb65b9c4600f577848e45cb9330548fe4f1d5bd0b7d0297616538d3e` |
| Image recipe and FluffyOS package source | `fb84a7fc52f06da7e43899d3b1a495941fc7953b` |
| Base | Kubuntu 26.04.1 LTS amd64 |
| Availability | Internal. The ISO, packages and handoff are under `release-review/dev53` on D:. |

All nine FluffyOS packages moved from `0.1.0~dev49` to `0.1.0~dev53`. The package build passed all 18 tests. The other 281 Debian inputs and the Snap payloads matched dev52. The handoff covers 2,458 Debian package and licence records. Media checks matched the upstream signed EFI files and kernel, verified the media checksums and sanitization, and compared the twelve supplied wallpapers pixel for pixel. [Image qualification](https://github.com/levkev/FluffyOS/issues/204)

The standard entry booted offline to Plasma Wayland at 800 × 600 in QEMU WHPX. After setting 125% scaling, the compact geometry and all seven Hub routes passed. The three shortcut files remained in Desktop, and their labels no longer sat behind widgets. **Install FluffyOS** opened branded Calamares Welcome from the dock. Scrolling the desktop cards reached **Desktop help** and opened the offline guide. [Live dock fix](https://github.com/levkev/FluffyOS/pull/203)

In a separate offline QEMU guest, Calamares installed to a blank 40 GiB VirtIO disk with a FAT32 EFI partition and an ext4 root. With the ISO detached and fresh Microsoft-enrolled firmware variables, the installation cold-booted under QEMU TCG to the FluffyOS greeter and Plasma Wayland. Secure Boot reported enabled and the kernel reported integrity lockdown. All nine dev53 packages were installed. The dock and Folder View used their installed defaults. The package audits, default desktop layout, and all seven Hub routes passed.

## Dev52

| Item | Evidence |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev52-amd64.iso` |
| SHA-256 | `8d688cdf53abfca773db2fa48dd2950ea0d721607779eb90daf0b891b743eb64` |
| Image recipe | `0f0097ced2f15615669447c2b4fb6d67e17c5434` |
| FluffyOS packages | `0.1.0~dev49` from `499dad314ae26a9951fe5b3668c17af1764d73e2` |
| Base | Kubuntu 26.04.1 LTS amd64 |
| Availability | Internal. Image and evidence are staged under `release-review/dev52` on D:. |

The three Software Properties packages move from `0.120.1+fluffyos1` to `0.120.1+fluffyos2`. These are the only manifest changes from dev51. The new Qt package waits for driver detection before the app exits and retains the APT policy fix. Media verification compared the packaged Qt module with its installed bytes, matched the EFI boot files and kernel to the pinned base, checked the GRUB configuration and compared all twelve supplied wallpapers pixel for pixel. [Driver-thread patch](https://github.com/levkev/FluffyOS/pull/192), [Image qualification](https://github.com/levkev/FluffyOS/issues/194)

The handoff includes the recipe and Ubuntu source, 290 pinned Debian package inputs, 2,458 installed package records, copyright notices, the same Snap payloads as dev51, and the build and test logs. Run `sha256sum -c handoff.sha256` inside `release-review/dev52` with the sibling bundles and pinned Kubuntu download available.

The exact image completed an offline guided ext4 installation in QEMU. With the ISO detached, the disk booted to Wayland with Secure Boot enabled and integrity lockdown. The fallback EFI loader matched Ubuntu's signed shim. All three installed package versions matched the image, `dpkg --audit` and `apt-get check` passed, and both APT policy regression checks passed in the installed session.

Fluffy Hub requested administrator authorization and opened native Additional Drivers. After closing the Software Sources dialog, the log contained no driver-thread exception. The two APT settings files and effective periodic policy matched the baseline, with automatic package downloads still at `0`. The virtual graphics adapter exposed no additional drivers. Mesa logged EGL diagnostics during Hub startup in QEMU. [Installed-image qualification](https://github.com/levkev/FluffyOS/issues/194)

### Standard live boot with software emulation

QEMU 11.1.4 booted the exact dev52 ISO via the unedited **Try or Install FluffyOS** entry with multi-threaded TCG, four virtual CPUs, 8 GiB RAM, VirtIO graphics and fresh Microsoft-enrolled OVMF variables. The VM was offline and had a read-only LUKS2 source, a blank 1 GiB backup disk and a read-only helper CD. **Try FluffyOS** opened Plasma Wayland. The guest reported Secure Boot and integrity lockdown, and the kernel command line was `BOOT_IMAGE=/casper/vmlinuz --- quiet splash`.

With the same device layout, an exact dev48 repeat stopped at a black screen after GRUB with no further ISO reads for 74 seconds. A fresh dev48 attempt with serial kernel logging reached the live chooser and recorded Secure Boot lockdown. The pinned Kubuntu 26.04.1 ISO also reached its chooser through the default entry with the same recovery devices as dev48. The earlier fatal-interrupt message did not recur during these runs. The stall and the earlier panic remain unexplained. Both encrypted source disk hashes were unchanged. Screenshots, QEMU observations and the serial trace are in the internal handoff. [TCG boot investigation](https://github.com/levkev/FluffyOS/issues/157)

### Encrypted installation and Safe Graphics recovery

The exact dev52 ISO completed guided ext4 installation with LUKS2 on a blank 40 GiB virtual disk with networking disabled. Calamares created a 300 MiB FAT32 EFI partition, a 4 GiB ext4 `/boot` partition, and a 35.71 GiB LUKS2 partition for the ext4 root.

With the ISO detached and Secure Boot enabled, Plymouth at 800 × 600 displayed the unlock input, keyboard layout and error message after an incorrect passphrase. The correct passphrase reached the branded sign-in screen. The installed system mounted ext4 on LUKS2, reported integrity lockdown and passed `dpkg --audit` and `apt-get check`. The signed fallback loader and expected component versions matched.

The offline Safe Graphics live session reported Secure Boot enabled and `nomodeset`. The source disk was attached read-only and opened as a read-only LUKS2 mapping. The root mounted with `ro,noload`, without journal replay. A fixture file copied to a separate virtual disk matched byte for byte and retained its SHA-256 after the backup disk was remounted. The encrypted source disk had the same SHA-256 before and after recovery. The ISO handoff on D: contains the screenshots, recovery logs and checksums. [Encrypted recovery qualification](https://github.com/levkev/FluffyOS/issues/196)

The first recovery attempt stopped while the piped console waited for passphrase input. A direct terminal retry completed, and both QCOW2 images passed the subsequent QEMU integrity checks.

### Native play and Gaming Mode

In an offline QEMU Wayland overlay of the dev52 installation, the desktop Game Library card opened KMines `4:25.12.3-0ubuntu1`, and a board accepted a move. With one tracked game, the System card showed **Auto**, an active FluffyOS GameMode request, and paused CPU and RAM updates. Closing KMines through its window released the request and resumed the readings. The installed package copyright file records the licences for the game and its bundled files.

The packaged service passed the six On, Auto and Off states with and without a game. Auto stayed active after a launcher crashed while its child and a second game scope survived. Losing one scope kept Auto active. Losing the final scope released the request. An independent Feral GameMode `1.8.2-2build1` request survived switching FluffyOS to Off. A saved Plasma animation duration change made while tracking a session survived policy restoration. Selecting On in Fluffy Hub and Off from the System card updated both controls and their status text.

The backing disk's SHA-256 was unchanged. The 16 service observations, package versions and desktop screenshots are in the internal dev52 evidence on D:. The signed-in Steam game and mod checks remain open. [Gaming policy qualification](https://github.com/levkev/FluffyOS/issues/198), [Steam qualification](https://github.com/levkev/FluffyOS/issues/133)

### Live desktop composition

The exact dev52 ISO ran offline in Plasma Wayland on a single VirtIO output. At 3440 × 1440 and 1920 × 1080 at 100%, the new Fluffy Neon wallpaper framed a separate right-facing V01 wolf-and-star mark, left navigation, centered dock, upper-right status tray and right-hand System, Game Library and Assistant cards. This follows the composition on the screen in V02. The supplied wallpaper depicts the wolf and city. The widgets display live measurements, installed games and the live session account. GPU telemetry was unavailable and indicated as such.

The default theme, dock pins, widget bounds and side placement passed at both large sizes. Fluffy Hub opened from the ultrawide dock. At widescreen size, KMines launched from its Game Library button and the System card showed one tracked game and paused CPU and RAM readings. All seven Hub routes rendered on Wayland and the unsupported route was rejected.

At 800 × 600 and 125% scale, the resized layout passed the widget bounds check. After explicitly resetting the theme layout at that size, the compact check passed and the standalone identity made room for the two scrollable widgets. Scrolling the cards exposed **Desktop help**, which opened the offline guide. Part of the live desktop shortcut labels sat behind the widgets. Selecting the installer shortcut and pressing Enter still reached Calamares Welcome. This VM had no installation target. The screenshots and logs are in the internal handoff. [Composition qualification](https://github.com/levkev/FluffyOS/issues/137), [compact shortcut overlap](https://github.com/levkev/FluffyOS/issues/201)

## Dev50

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev50-amd64.iso` |
| SHA-256 | `632a2bf0f3a602f7bfa0ea3c27d1405a179f5eec9977ed23dbaa2de4dcd2878e` |
| Image recipe checkout | `dd7b80b47ebd6fc88bff4df41858b80d9a374275` |
| FluffyOS package checkout | `499dad314ae26a9951fe5b3668c17af1764d73e2` |
| FluffyOS components | Nine `0.1.0~dev49` packages |

Dev50 adds Ubuntu's native Steam bootstrap, device rules, and their pinned amd64 and i386 runtime closure to the dev49 image. The signed Ubuntu archive resolved the 245 additional inputs. In a disposable dev49 installation, the package transaction ran offline, refused removals and passed the dependency and dpkg checks. After a cold boot, Fluffy Hub detected Steam and opened Valve's sign-in screen after downloading the client. [Steam image qualification](https://github.com/levkev/FluffyOS/issues/171)

The full build passed the injected ISO writer failure test. The staged image's SHA-256 and media MD5 checks passed, its EFI files and kernel matched the base, and all twelve wallpaper comparisons passed. The media audit verified all 245 new package versions, the launcher, the 32-bit graphics libraries and the absence of Steam client state in the image. The Snap inventory is identical to dev49. The ISO, package and licence inventories, image source archive, Steam runtime inputs and logs are staged under `release-review/dev50` on D:. APT emitted a logging diagnostic because the build chroot has no pseudo-terminal. The package installation and image build completed.

The exact image completed a normal guided ext4 installation on a blank 40 GiB disk with networking disabled. With the ISO removed, a cold boot with Secure Boot enabled reached Fluffy Neon on Wayland. The first desktop displayed the Steam dock launcher. The offline audit found the native launcher and device rules, the i386 architecture and the expected 32-bit Vulkan package. The dpkg and APT checks passed.

A networked overlay of that installation opened Steam from the dock. The bootstrap downloaded the client, and Valve's sign-in screen loaded. The test stopped at sign-in, and the offline installation disk still matched its recorded SHA-256. Signed-in Proton, physical hardware and native workload measurements remain open. [Signed-in Proton](https://github.com/levkev/FluffyOS/issues/133), [physical displays](https://github.com/levkev/FluffyOS/issues/55), [performance](https://github.com/levkev/FluffyOS/issues/84)

The exact ISO booted in QEMU WHPX with networking disabled. The [Vulkan probe](../tools/smoke-vulkan-i386.c) entered as an ELF i386 process using `/lib/ld-linux.so.2` and resolved `libvulkan.so.1` from `/usr/lib/i386-linux-gnu`. The live session's unmodified Mesa `26.2.4-1ubuntu1~26.04.1` llvmpipe driver reported Vulkan `1.4.354`, accepted a graphics queue submission and signaled the fence. The probe was built with Clang 23.1.7 against Ubuntu's verified Vulkan headers and the pinned i386 runtime libraries, then transferred on read-only media. The initial Clang build faulted because the raw process entry point inherited a stack layout different from a normal C function call. The corrected probe aligned its stack on entry and passed on a fresh boot. [Dev50 i386 Vulkan qualification](https://github.com/levkev/FluffyOS/issues/176)

### Standard-user authorization

On an offline dev50 overlay, a new account with only its private group signed into the active Plasma Wayland session. It opened Desktop setup, applied and undid Compact density, and cancelled the desktop Power prompt. The Hub opened Discover without an administrator prompt.

The Hub's Additional Drivers action, Discover's KMines removal, Ubuntu Backports toggle and LVFS testing toggle each requested the VM administrator's credentials. The standard user's password was rejected and cancelling returned to the respective app. KMines remained installed, Backports stayed enabled and the LVFS testing remote stayed disabled. The denial and cancellation checks left the sampled APT and modprobe configuration and dpkg status byte-identical, with no root Software Properties process running. [Standard-user qualification](https://github.com/levkev/FluffyOS/issues/184)

After successful administrator authentication, Ubuntu Software Properties `0.120.1` opened on Additional Drivers and reported no additional drivers for the VM. Closing the window without editing a setting rewrote `/etc/apt/apt.conf.d/10periodic` and `20auto-upgrades`. A fresh dev50 overlay matched the pre-test file hashes and reported `APT::Periodic::Download-Upgradeable-Packages` as `0`. After the authorized launch the effective value was `1`. The backing disk's SHA-256 matched its recorded value after both VM runs. The [native install and update authorization paths](#dev54-discover-authorization) passed in later dev54 testing. Physical driver changes need separate qualification. [APT policy preservation](https://github.com/levkev/FluffyOS/issues/185), [package authorization follow-up](https://github.com/levkev/FluffyOS/issues/186)

### Guided encrypted installation

The exact dev50 ISO completed an offline guided ext4/LUKS2 installation on a blank 40 GiB VirtIO disk. Calamares listed the changes to that disk before confirmation, including a 300 MiB FAT32 EFI partition, a 4 GiB ext4 `/boot` partition and a 35.71 GiB LUKS2 partition for the ext4 root.

With the ISO detached and fresh Microsoft-enrolled OVMF variables, disk boot worked in QEMU TCG with standard VGA. At 1280 × 800 and 800 × 600, a wrong passphrase returned a readable error below the focused retry field, instructions and keyboard indicator. The correct passphrase resumed the branded Plymouth splash and reached sign-in at both resolutions.

The installed 1280 × 800 Wayland session reported Secure Boot enabled and integrity lockdown. The EFI fallback matched the installed signed shim, and a new FluffyOS shim entry appeared first in the boot order. The LUKS2 mapping contained the ext4 root. All nine FluffyOS components and the pinned Steam bootstrap and i386 Vulkan packages were present. The dpkg and APT checks passed. [Dev50 encrypted installation](https://github.com/levkev/FluffyOS/issues/181)

### Safe Graphics and encrypted recovery

The exact dev50 ISO booted offline through **FluffyOS (safe graphics)** in QEMU with Secure Boot enabled. The kernel command line included `nomodeset`. Try FluffyOS opened the live desktop, and the Assistant opened **Recover from a boot problem** without a network connection.

The live console opened the encrypted dev48 test installation as a read-only LUKS2 mapping and mounted the ext4 root with journal replay disabled. A test file matched the original byte-for-byte and by SHA-256, including after reopening the separate backup disk. Both mounts and the mapping closed. The encrypted source disk's SHA-256 matched before and after recovery. [Dev50 Safe Graphics qualification](https://github.com/levkev/FluffyOS/issues/174)

The same dev50 ISO also recovered a verification file from the fresh dev50 encrypted installation. The Safe Graphics live session confirmed `nomodeset` and Secure Boot. QEMU exposed the source disk read-only, and the console opened the LUKS2 mapping read-only and mounted ext4 with journal replay disabled. The file matched the original bytes and SHA-256, including after the separate backup disk was remounted. The source disk's SHA-256 matched before and after recovery, and both virtual disks passed `qemu-img check`. The internal verification directory on D: contains the installer and unlock screenshots, package audit, recovery log and before-and-after checksums. [Fresh dev50 recovery evidence](https://github.com/levkev/FluffyOS/issues/181)

### Verify the internal handoff

Run `sha256sum --check --strict handoff.sha256` from `D:/FluffyOS-dev/release-review/dev50`. The verified list covers 329 files, including the ISO, pinned Kubuntu base, all 287 Debian build inputs, the FluffyOS source snapshots and retained upstream sources. Preserve the relative paths to the dev49 and dev45 bundles and the Kubuntu download. All 2,458 Debian package rows matched the staged image manifest and referenced one of 1,276 verified copyright notices.

The three Ubuntu Steam bootstrap source files are staged in `corresponding-source/steam-installer`. The signed Ubuntu Resolute source index verified with the keyring from the staged ISO. The retained descriptor and archives matched that index, and the archive sizes and SHA-256 values matched the descriptor. [Ubuntu Steam source package](https://packages.ubuntu.com/source/resolute/steam-installer)

### Virtual desktop performance

On December 11, 2026, clean Kubuntu 26.04.1 and the offline dev50 installation ran sequentially in disposable overlays. Both used QEMU 11.1.4 with WHPX on an Intel Core Ultra 7 265KF, four vCPUs, 8 GiB of RAM, no networking, and VirtIO video at 1280 × 800, 74.99 Hz and 100% scale. The Plasma sessions were unlocked on Wayland. Both ran Linux `7.0.0-30-generic` and KWin `4:6.6.6-0ubuntu0.1`. Kubuntu used Plasma Workspace `4:6.6.6-0ubuntu0.1` and Mesa `26.0.8-1ubuntu0.3`. Dev50 used Workspace `4:6.6.6-0ubuntu0.1+fluffyos1` and Mesa `26.2.4-1ubuntu1~26.04.1`.

Each profile settled for 30 seconds before three 60-second samples. The probe calculated active CPU from the change in user, nice, system, IRQ and soft IRQ ticks in `/proc/stat`, normalized to one vCPU. At the end of each interval it summed process PSS from `/proc/*/smaps_rollup`, which apportions shared pages among the processes using them.

| Profile | CPU per sample (% of one vCPU) | Median CPU (%) | Guest PSS per sample (MiB) | Median guest PSS (MiB) |
| --- | --- | ---: | --- | ---: |
| Stock Kubuntu | 0.12, 9.65, 0.07 | 0.12 | 1281.21, 1278.45, 1278.47 | 1278.47 |
| Shipped Fluffy Neon, normal motion | 1.10, 2.43, 1.05 | 1.10 | 1156.08, 1159.78, 1159.82 | 1159.78 |
| Fluffy High Contrast, reduced motion | 1.15, 1.08, 1.10 | 1.10 | 1160.30, 1158.29, 1158.44 | 1158.44 |
| Fluffy Neon, KMines tracked and card readings paused | 0.27, 0.23, 0.28 | 0.27 | 1198.95, 1199.03, 1199.11 | 1199.03 |

| Profile | Plasma Shell PSS (MiB) | KWin PSS (MiB) | ksystemstats PSS (MiB) | FluffyOS gaming service PSS (MiB) | KMines PSS (MiB) |
| --- | ---: | ---: | ---: | ---: | ---: |
| Stock Kubuntu | 338.41 | 130.47 | — | — | — |
| Fluffy Neon | 351.08 | 118.30 | 6.94 | 3.13 | — |
| High Contrast, reduced motion | 354.22 | 118.83 | 7.03 | 3.16 | — |
| Gaming Mode | 356.09 | 119.65 | 6.99 | 3.16 | 61.50 |

Fluffy Neon added 0.98 percentage points of one vCPU at the median. Both installations showed CPU variability, including the 9.65% stock interval. The stock Discover notifier and PackageKit together used 190.77 MiB median PSS, compared with 59.00 MiB in Fluffy Neon. Those background-service differences and the Mesa and Workspace changes limit how much of the aggregate difference can be attributed to the FluffyOS desktop.

The opaque cards were visible in the reduced-motion profile. During the KMines run, each policy check showed one tracked game and an effective GameMode request owned by FluffyOS. The card displayed paused readings with the game open and resumed live CPU and RAM readings when the game closed. After sampling, three Wayland `fluffy-hub --smoke-test` runs rendered and exited in 0.398, 0.264 and 0.316 seconds. The runs emitted EGL DRI2 warnings in this guest. The timings cover process launch through smoke-test exit after the first rendered frame. Native startup responsiveness, GPU and power readings, and repeated game frame timings remain open. [Dev50 measurements](https://github.com/levkev/FluffyOS/issues/178), [native qualification](https://github.com/levkev/FluffyOS/issues/84)

## Software Properties fix for the next image

The image recipe stages the matching Qt, Python and common packages rebuilt from signed Ubuntu source `0.120.1` as `0.120.1+fluffyos1`. The Qt form suppresses signals while displaying the saved APT update policy. An explicit action on a radio button still saves the selected policy. The Qt regression tests failed against the unmodified Ubuntu source and passed against the rebuilt packages installed on an offline dev50 overlay. The source build completed with its upstream test suite enabled. [APT policy preservation](https://github.com/levkev/FluffyOS/issues/185)

A standard Wayland account opened Additional Drivers from the Hub. Cancelling and authorizing an open-and-close both preserved the default APT configuration files byte-for-byte. An administrator then selected **Weekly** and **Only notify about available updates** in the native Updates tab. The new APT policy took effect, and reopening Additional Drivers and viewing the Updates tab preserved the custom files and effective values. The upstream Qt driver thread emitted a cleanup diagnostic when closing the window. The tool closed and the package audits passed.

The image writer failure test used all 290 inputs. It installed the packages offline, verified the patched Qt package inside the image filesystem and confirmed that a failed ISO write cleaned up its output. The next ISO still needs a normal build and boot verification.

## Dev49

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev49-amd64.iso` |
| SHA-256 | `e08f2c66855afd641a5673d356da3f645187b3a52fa6addc4dad49efb50998ec` |
| Image recipe checkout | `44419cc4e9a80561563557ae8ea5d0641f00d8c3` |
| FluffyOS package checkout | `499dad314ae26a9951fe5b3668c17af1764d73e2` |
| FluffyOS components | Nine `0.1.0~dev49` packages |

The build verified all 42 package inputs and passed the writer failure check. The image passed SHA-256, media MD5, sanitization and all twelve artwork comparisons. The EFI files, kernel and GRUB configuration matched the verified inputs. The wallpaper removal hook matched the one in the tested Debian package byte-for-byte, and both generated overrides matched the tested input files. The nine FluffyOS versions are the only dev48 manifest changes, and the Snap inventory matches dev48. The image, exact source snapshots and licence inventories are staged on D: for internal review. [Dev49 qualification](https://github.com/levkev/FluffyOS/issues/166)

### Verify the internal handoff

From `D:/FluffyOS-dev/release-review/dev49`, run `sha256sum --check --strict handoff.sha256`. The 79 paths include the exact ISO, all 42 Debian build inputs, both FluffyOS source snapshots, the retained upstream source descriptors and archives, and the package and licence inventories. Keep the relative paths to `release-review/dev45` and `downloads/kubuntu-26.04.1` when moving the handoff. The check reads the retained files in place.

The Kubuntu checksum signature verified against the signer pinned in the [base manifest](../config/base-manifest.json). Both FluffyOS source archives identify the commits listed above. Five retained Debian source descriptors matched the sizes and SHA-256 values of their nine archive components. The package and licence tables matched all 2,302 image manifest entries. All entries reference a notice, and all 1,270 distinct archived notices matched their named checksums. The Snap lists cover ten unique payloads across twenty paths. Eight payloads have blank embedded licence declarations and remain under manual review. [Distribution review](distribution-review.md), [release review](https://github.com/levkev/FluffyOS/issues/79)

The dev49 image manifest contains no native Steam launcher or i386 runtime packages. Fluffy Hub offers Steam setup. The first-desktop native Steam requirement and the signed-in Proton test are separate open checks. [Steam image requirement](https://github.com/levkev/FluffyOS/issues/171), [signed-in Proton](https://github.com/levkev/FluffyOS/issues/133)

### Fresh installation and removal

The normal installation path completed a guided offline ext4 install on a blank 40 GiB VirtIO disk. After detaching the ISO, fresh Microsoft-enrolled OVMF firmware recreated the FluffyOS signed shim entry. The installed desktop reported Wayland, Secure Boot and integrity lockdown. All nine dev49 packages were present and the package audit was clear.

With Breeze selected, APT removed exactly those nine packages in a writable overlay. The original login overrides were retired automatically. A cold boot with Secure Boot firmware and the helper disk detached reached the readable Kubuntu greeter. Sign-in reached Breeze and the lock screen used the Kubuntu background. The data fixture retained its SHA-256, the package audits passed and the backing disk's SHA-256 matched before and after the test. Physical hardware, native workload and signed-in Steam qualification remain open. [Physical displays](https://github.com/levkev/FluffyOS/issues/55), [Performance](https://github.com/levkev/FluffyOS/issues/84), [Steam](https://github.com/levkev/FluffyOS/issues/133)

### Live recovery from an encrypted installation

The staged dev49 ISO booted into the live session in QEMU with Secure Boot enabled and networking disconnected. The live desktop's Assistant opened the offline **Recover from a boot problem** article. In the text console, the recovery check opened the encrypted dev48 test installation as a read-only LUKS2 mapping and mounted its ext4 root with journal replay disabled. It copied a test document to a separate 1 GiB virtual disk. The copies matched byte-for-byte and by SHA-256, including after reopening the backup disk. Both mounts were closed, the LUKS mapping was removed and the encrypted source disk's SHA-256 matched before and after recovery.

The console log, before-and-after source checksums and live desktop screenshots are staged in `release-review/dev49/verification` on D:. [Recovery qualification](https://github.com/levkev/FluffyOS/issues/169)

### Package checks

The nine `0.1.0~dev49` packages were built from `499dad314ae26a9951fe5b3668c17af1764d73e2` and passed all 18 checks. The new artwork removal test covers package-only installations, an upgrade with installed branding, repeat removal, edited settings and symlinks. The packages, corresponding source archive and checksums are staged in `release-review/dev49` on D:.

A disposable overlay of the encrypted dev48 ISO installation upgraded all nine packages in a single local APT transaction. The original sign-in and lock-screen overrides matched their image contents after the upgrade. Fluffy Neon sign-in and screen lock worked after a cold boot. Removing the nine packages then retired both original overrides without a manual reset. A second cold boot reached the readable Kubuntu greeter, Breeze on Wayland and the Kubuntu lock-screen background. The recovery fixture retained its SHA-256, both package checks passed, and the independent Plymouth disk-unlock theme remained readable. [Sign-in restoration issue](https://github.com/levkev/FluffyOS/issues/162)

## Dev48

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev48-amd64.iso` |
| SHA-256 | `2cd566a0a95b80350edd258b4cdf2f05f9272df4f99cdb710793d17fdf46826a` |
| Image recipe checkout | `a9ef88ea6d85d28560a36dffe9e98cf871c6d926` |
| FluffyOS package checkout | `c5386c4078ed1d421f49289973399de664fe2965` |
| FluffyOS components | Nine `0.1.0~dev48` packages |

The clean package build passed all 17 checks, including the card-colour regression. The disposable signed APT upgrade from dev47 preserved the Forest Green wallpaper and saved appearance settings. APT verified the signed repository and rejected an unrelated key. The ISO build verified 42 package inputs, passed the writer failure check and matched the pinned EFI files and kernel. The staged image passed SHA-256, media MD5, sanitization and artwork checks. Only the nine FluffyOS package versions differ from the dev47 manifest. The source and licence evidence accompany the internal ISO on D:. [Card-colour fix](https://github.com/levkev/FluffyOS/pull/155), [Dev48 qualification](https://github.com/levkev/FluffyOS/issues/156)

The exact dev48 ISO completed a guided offline ext4 installation with LUKS2 encryption on a blank 40 GiB VirtIO disk. With the ISO detached and fresh Microsoft-enrolled OVMF variables, the disk reached the branded 1280 × 800 unlock screen. A deliberately wrong passphrase returned to the unlock field with the error and keyboard hint visible. The correct passphrase reached the branded sign-in screen. The installed session reported Wayland, Secure Boot and integrity lockdown. The firmware recreated the FluffyOS signed shim entry and placed it first in the boot order. All nine dev48 packages were installed, and the dpkg audit and APT dependency check passed.

Fluffy Hub previewed and applied Forest Green with its second wallpaper. Restore previous profile brought back the Fluffy Neon wallpaper and palette. The Hub exited successfully. The log contained two libEGL DRI2 warnings from the VM and no card-colour binding warnings.

A separate Secure Boot live session unlocked the installed LUKS2 root and mounted ext4 read-only with journal replay disabled. It copied the verification file to a separate disposable disk. The file bytes and SHA-256 matched, and both filesystems unmounted before the encrypted mapping closed. The source disk image had the same SHA-256 before and after recovery. The first QEMU TCG live attempt displayed a fatal interrupt before the chooser. The retry reached the chooser with serial diagnostics enabled, and the first failure remains open for investigation. [VM live boot follow-up](https://github.com/levkev/FluffyOS/issues/157)

Dev48 is for internal review. The [engineering handoff](dev48-handoff.md) indexes the staged artifacts, runtime screenshots and remaining checks. Physical hardware, native performance and the signed-in Steam Proton workflow remain open. [Physical displays](https://github.com/levkev/FluffyOS/issues/55), [Performance qualification](https://github.com/levkev/FluffyOS/issues/84), [Steam qualification](https://github.com/levkev/FluffyOS/issues/133)

## Dev47

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev47-amd64.iso` |
| SHA-256 | `6eda3d1372d6e0741fe937b1da4c702bea14c79e08c94e9c83e22f038afba765` |
| Image recipe checkout | `2ab0b564fafc0517958119deb6e95a8f460f74da` |
| FluffyOS package checkout | `30684f4b029599ae7aa92db3a24618c0ea9da346` |
| FluffyOS components | Nine `0.1.0~dev47` packages |

The clean package build passed all 17 checks. The image build matched all 42 package digests and passed the writer failure regression. The staged ISO passed SHA-256, media MD5, sanitization and signed EFI checks. All twelve installed wallpapers decoded to the same pixels as the supplied originals. The package manifest differs from dev46 only in the nine FluffyOS package versions, and the Snap payload digests are unchanged. The package inventory and Debian notices accompany the staged image. [Wallpaper change](https://github.com/levkev/FluffyOS/pull/150), [Dev47 qualification](https://github.com/levkev/FluffyOS/issues/152)

The exact ISO showed the new Fluffy Neon artwork in the live chooser and desktop and completed an offline guided ext4 install to a blank 40 GiB VirtIO disk. With the installer detached and fresh Microsoft-enrolled OVMF variables, the disk booted automatically under Secure Boot and recreated the FluffyOS signed-shim entry. The new artwork appeared at sign-in and on the installed Wayland desktop. Integrity lockdown, all nine FluffyOS packages, removal of live-only installer packages, and both package audits verified.

In Personalise, the installed Hub showed all six presets. Forest Green’s first wallpaper previewed and applied with its green palette, and Restore previous profile returned to Fluffy Neon. The Hub logged a card-colour binding warning during the transition. [Card colour follow-up](https://github.com/levkev/FluffyOS/issues/153)

Dev47 is for internal review. Physical hardware testing, native workload measurements and the signed-in Steam Proton workflow remain open. [Physical displays](https://github.com/levkev/FluffyOS/issues/55), [Performance qualification](https://github.com/levkev/FluffyOS/issues/84), [Steam qualification](https://github.com/levkev/FluffyOS/issues/133)

## Dev46

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev46-amd64.iso` |
| SHA-256 | `600a2cac2db41c391f12f641fc0099d978a84579d9dea29cdc38cda2ee2b2ac5` |
| Image recipe checkout | `338f307423f36f6bf1b53a3085ba4f4c9817a22b` |
| FluffyOS package checkout | `59c3d8110908ac3c66174bb92102fb5b33016f2e` |
| FluffyOS components | Nine unchanged `0.1.0~dev45` packages |

The builder disables Calamares’s fallback overwrite so the installed EFI system partition keeps Ubuntu’s signed shim. The writer failure regression verified the generated setting and confirmed that a failed write cleans up the output. The exact ISO passed its SHA-256 and media MD5 checks. Its live EFI files, kernel and GRUB menu match the verified inputs. The 42 package digests, filesystem manifest, package inventory, license index and Snap payload digests match dev45. [Fallback issue](https://github.com/levkev/FluffyOS/issues/147), [installer change](https://github.com/levkev/FluffyOS/pull/148)

The exact dev46 ISO completed a guided offline ext4 install to a blank 40 GiB VirtIO disk under QEMU WHPX. With the installation media detached and fresh Microsoft-enrolled OVMF variables, QEMU TCG booted the disk automatically into Fluffy Neon on Wayland. The guest reported Secure Boot and integrity lockdown. The EFI fallback file matched the installed signed shim, and the recreated FluffyOS entry for that shim was first in the boot order. The installed system detected the VirtIO graphics module. All nine FluffyOS packages were present, the four Calamares packages and live chooser were absent, and the package audits passed.

A separate QEMU TCG live boot reached the Wayland desktop through Safe Graphics. The guest reported Secure Boot enabled and the kernel command line contained nomodeset.

A separate guided ext4/LUKS2 installation from dev46 reached the branded Plymouth prompt on a disk-only Secure Boot cold boot. The retained 1280 × 800 and 800 × 600 retry screenshots show the wrong-passphrase message beneath the focused entry, unlock instructions and keyboard indicator. Entering the correct passphrase reached sign-in at both resolutions. [Passphrase retry qualification](https://github.com/levkev/FluffyOS/issues/119)

Dev46 is for internal review. Physical hardware qualification, native workload measurements and the signed-in Steam Proton flow remain open. [Hardware qualification](https://github.com/levkev/FluffyOS/issues/55), [performance qualification](https://github.com/levkev/FluffyOS/issues/84), [Steam qualification](https://github.com/levkev/FluffyOS/issues/133)

## Dev45

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev45-amd64.iso` |
| SHA-256 | `01b222a17bb44318b69c5f840190bfc32583f09fe48d7aef0eb52b72f37f30ab` |
| Image recipe checkout | `a159c1c88b81c4cf45390b92f5fabff9a17cfe82` |
| FluffyOS package checkout | `59c3d8110908ac3c66174bb92102fb5b33016f2e` |
| FluffyOS components | Nine `0.1.0~dev45` packages |

The package build passed all 17 checks. All 42 staged package inputs match the recorded SHA-256 hashes. The installed manifest differs from dev44 only in the nine FluffyOS package versions, and the Snap payload hashes match. The ISO passed its SHA-256 and media MD5 checks. Its EFI files and kernel match the pinned Kubuntu base, and its GRUB configuration matches the checked transform. The image contains the compact layout and keyboard scrolling changes. [Dev45 qualification](https://github.com/levkev/FluffyOS/issues/145)

The live Wayland session passed the desktop layout check at 800 × 600 with 100% and 125% scaling and after its first transition to 2560 × 1080. All seven Hub routes opened at each size. From the compact desktop, keyboard navigation opened the offline Desktop Help page. The regular and Safe Graphics boot logs both show the GRUB menu without the platform-command warning. [Compact startup](https://github.com/levkev/FluffyOS/pull/143), [GRUB warning](https://github.com/levkev/FluffyOS/pull/144)

In a separate QEMU TCG boot of the staged ISO, Safe Graphics reached the live Wayland desktop. `mokutil --sb-state` reported `SecureBoot enabled`, and `/proc/cmdline` contained `nomodeset`.

The graphical installer completed an offline ext4 installation on a fresh 40 GiB virtual disk. QEMU WHPX paused with a virtual-CPU error during the installer-requested restart. With the installation media detached, a new QEMU process booted the same disk into the branded sign-in and the Fluffy Neon Wayland desktop. Welcome opened native Wi-Fi & Networking. All nine installed FluffyOS packages reported `0.1.0~dev45`. `dpkg --audit` returned no findings and `apt-get check` passed. The session passed the stock layout check at 1280 × 800, the bounds check after shrinking to 800 × 600 at 125%, and the side placement check on the first transition to 2560 × 1080. All seven Hub routes opened at each size.

A disposable copy of the installed disk reached Wayland under Secure Boot after selecting `EFI/ubuntu/shimx64.efi` in Microsoft-enrolled OVMF. The kernel reported integrity lockdown and loaded `virtio_gpu`. The installed EFI and root filesystems were FAT32 and ext4. All four Calamares packages and the live chooser were absent. KWin crashed once at sign-in in this TCG run and the desktop recovered. With fresh firmware variables, Secure Boot rejected the default EFI fallback because it pointed directly to GRUB. Replacing the fallback with the installed shim on the disposable copy let blank firmware boot automatically and recreate the FluffyOS entry. [Installer qualification](https://github.com/levkev/FluffyOS/issues/67), [fallback defect](https://github.com/levkev/FluffyOS/issues/147)

Dev45 is for internal review. Physical hardware qualification, native workload measurements and the signed-in Steam Proton flow remain open. [Hardware qualification](https://github.com/levkev/FluffyOS/issues/55), [performance qualification](https://github.com/levkev/FluffyOS/issues/84), [Steam qualification](https://github.com/levkev/FluffyOS/issues/133)

## Dev44

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev44-amd64.iso` |
| SHA-256 | `e483b72abda4e3f7825d04adde016f6c820982325e508e81fcccdc35d1600475` |
| Image recipe checkout | `7b8ec3d3f6b32d0c1d305c21a1180ff35927e7a2` |
| Plasma Workspace | `4:6.6.6-0ubuntu0.1+fluffyos1` |

The exact ISO passed an offline ext4 VM install and the first-login Network Settings action. The live and installed Wayland desktops restored right-hand card placement when expanding from 800 × 600 at 125% scale to a new 2560 × 1080 layout. The installation restored a saved custom card position and width at 3440 × 1440. Safe Graphics reached the live desktop with Secure Boot enabled. A compact first login omitted the cards, and GRUB printed a warning before the live menu. [Display resize](https://github.com/levkev/FluffyOS/pull/140), [compact startup](https://github.com/levkev/FluffyOS/issues/141), [GRUB warning](https://github.com/levkev/FluffyOS/issues/142)

## Dev43

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev43-amd64.iso` |
| SHA-256 | `e33eb666986566cde32960b2f081611c0550659f8085da92224e8c6c1abf55fc` |
| Image recipe checkout | `55b8a6bdc3173e9ace9e8769b37497a9f6ff693d` |
| FluffyOS components | Nine unchanged `0.1.0~dev42` packages |
| Welcome Center | `6.6.7-0ubuntu0.1+fluffyos1` with matching Kubuntu Plasma runtime libraries |

The full build passed with the three matching Plasma runtime packages. The writer failure regression also passed with the same package inputs. The staged image passed SHA-256, media integrity and sanitization checks, and its signed EFI components and kernel matched the pinned base. Checks covered 13 packaged inputs, 12 source files, archived notices for all 2,302 Debian packages, and the same ten Snap payload hashes as dev42. All nine FluffyOS packages match the dev42 package bytes.

The exact image completed an offline ext4 install on a fresh 40 GiB VirtIO disk in QEMU WHPX. With the optical drive empty, first sign-in opened Plasma Welcome on Wayland. Tab and Space opened native Wi-Fi & Networking from the revised page, and the Fluffy Hub action still opened offline setup. The German network directions and button fit at 800 × 600 and 125% scale on the installed system. The intended Plasma package versions were installed, and `dpkg --audit` and `apt-get check` passed. [Dev43 qualification](https://github.com/levkev/FluffyOS/issues/135)

Hardware qualification, native workload measurements and signed-in Steam remain open. The image is for internal review. [Hardware qualification](https://github.com/levkev/FluffyOS/issues/55), [performance qualification](https://github.com/levkev/FluffyOS/issues/84), [Steam qualification](https://github.com/levkev/FluffyOS/issues/133)

The installed dev43 desktop was checked at 1920 × 1080, 3440 × 1440 and 800 × 600 at 125% scale in a disposable overlay. The default ultrawide composition kept the right card stack clear of the center, and the dock opened Fluffy Hub. KMahjongg launched from the card, and Gaming Mode paused and resumed the card readings when the game opened and closed. At compact size, scrolling reached offline Help. Expanding from compact to an unsaved wide mode left the cards near the left edge. Returning to a saved ultrawide mode restored its right-hand composition. [Display qualification](https://github.com/levkev/FluffyOS/issues/137), [resize defect](https://github.com/levkev/FluffyOS/issues/138)

## Dev42

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev42-amd64.iso` |
| SHA-256 | `0e0f20d4e7374d8fbc2076261ae677cec4681b2863a105e47f3cf3eb2dabc035` |
| Image recipe checkout | `52ea74cab48004fbb0bbd5ef59ddf4723eb52b9c` |
| Package source checkout | `b6cbaadfe1a930ded8e737a38210b3ab51d58882` |
| Base and kernel | Kubuntu 26.04.1 LTS, amd64, Linux 7.0.0-30-generic |

The clean package build passed all 17 tests. The signed dev41-to-dev42 APT test verified both release signatures, refreshed the index twice, upgraded all nine packages and rejected an unrelated signing key. A regression test forced the ISO writer to fail with status 73 and checked that the builder left no staging directory or output. The subsequent full image build succeeded.

The staged image passed SHA-256, media integrity and sanitization checks. Its signed EFI files and kernel match the pinned Kubuntu base. Checks also covered all nine package inputs, six source files and archived notices for all 2,302 Debian packages. The ten bundled Snap payloads and their digests match dev41.

In a separate QEMU TCG live boot, the safe graphics entry reached the graphical chooser and Fluffy Neon desktop. The live console reported Secure Boot, integrity lockdown and `nomodeset`. The emulated desktop took longer to settle than the WHPX install session.

The image contains the first-run setup and the updated read-only encrypted recovery guide. The exact ISO completed a normal offline ext4 installation to a blank 40 GiB VirtIO disk under QEMU WHPX. With the optical drive empty, the first sign-in reached Fluffy Neon on Wayland and opened branded Plasma Welcome automatically. Its Fluffy Hub action opened setup. The disconnected guest reported optional downloads as deferred, and Tab and Space opened the offline guide. After skipping setup, reopening Hub from the dock kept the prompt dismissed and Tools still offered Desktop setup. All nine installed packages passed `dpkg --audit` and `apt-get check`. [Dev42 qualification](https://github.com/levkev/FluffyOS/issues/128)

The stock Plasma Welcome network page describes the tray at the bottom right. Fluffy Neon places it at the upper right, and Fluffy Hub Setup opens Network settings directly. [Welcome directions](https://github.com/levkev/FluffyOS/issues/132)

Physical boot, native performance and signed-in Steam remain open. The ISO is for internal review. [Test matrix](test-matrix.md), [Steam qualification](https://github.com/levkev/FluffyOS/issues/133), [distribution review](distribution-review.md)

## Dev41

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev41-amd64.iso` |
| SHA-256 | `42710bb871951db93c179dd70bf996d087c73ed7d35ec57748def8ceec58ac64` |
| Build checkout | `87fe77f3cffbe0d4bb68294d9cf4866dc0e2ea7f` |
| Base and kernel | Kubuntu 26.04.1 LTS, amd64, Linux 7.0.0-30-generic |

The internal bundle passed image integrity and sanitization checks. The EFI components and kernel match the pinned Kubuntu base. The live initramfs and squashfs contain the same revised Plymouth configuration. The bundle contains nine verified package inputs, six verified source files, 2,302 indexed Debian notices and ten distinct Snap payload hashes. The Snap paths and hashes match dev40, so the same per-payload license review applies.

All 17 package tests and the Debian license collector regression passed. The signed dev40-to-dev41 APT upgrade verified both signatures, upgraded all nine packages and rejected an unrelated signing key.

The exact dev41 ISO reached Calamares in the offline Secure Boot VM. The installer presented the guided ext4 and LUKS2 layout for its empty virtual disk and started installation. Disk-only unlock and live recovery checks for this image are in progress. [Dev41 qualification](https://github.com/levkev/FluffyOS/issues/122)

## Dev40

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev40-amd64.iso` |
| SHA-256 | `476b4cbd759e398b22073875a1704fb7e321bedc76ce428f7bb638acbce23ada` |
| Build checkout | `bada6e72c7b461e63a147c27a939e09585169344` |
| Base | Kubuntu 26.04.1 LTS, Resolute, amd64 |
| Kernel in media | Linux 7.0.0-30-generic |
| Inventory | 2,302 installed Debian packages and 10 distinct bundled Snap payload hashes |

The local bundle contains the exact ISO, nine FluffyOS packages, build inputs, filesystem and package inventories, corresponding source and verification evidence. The ISO passed SHA-256, media integrity and sanitization checks. The kernel and signed EFI files match the pinned Kubuntu base. All staged package and source hashes were checked. [Image qualification](https://github.com/levkev/FluffyOS/issues/110)

The license index covers all 2,302 Debian packages. It distinguishes 2,011 machine-readable DEP-5 notices and 291 free-form notices. The archive preserves 1,270 distinct notices and 17 shared license text entries. Every package maps to an archived notice whose SHA-256 was checked. [License inventory qualification](https://github.com/levkev/FluffyOS/issues/115)

The `snap-licenses.tsv` inventory matches the ten distinct Snap payload hashes. The embedded metadata declares MIT for `mesa-2404` revision 1839 and GPL-3.0 for `snapd` revision 27710. The other eight omit the license field. The individual bundled components still need review before public distribution. [Snap license evidence](https://github.com/levkev/FluffyOS/issues/117)

The exact ISO booted through the safe graphics entry with Secure Boot enabled under QEMU TCG. The live console reported integrity lockdown and `nomodeset`.

In a separate QEMU boot of the same ISO, one-time GRUB arguments disabled DRM and the firmware framebuffer. Plymouth waited for a renderer, then automatically showed the text splash on tty1 in its boot trace. The live initramfs resolved `text.plymouth` to the FluffyOS theme. Readability on a physical display and interaction with disk-unlock prompts remain open. [Text fallback qualification](https://github.com/levkev/FluffyOS/issues/112)

The normal offline install on an empty 40 GiB VirtIO disk created a FAT32 EFI partition and an ext4 system partition. A cold boot with no media in the optical drive reached Fluffy Neon on Wayland. All nine dev40 packages were present and the package audit returned no findings. All six Hub routes rendered on Wayland, and the unsupported route exited with status 1.

In a separate offline install, Calamares created a FAT32 EFI partition, a separate ext4 `/boot`, and an ext4 root inside LUKS2. The disk-only cold boot reported Secure Boot and integrity lockdown. The wrong passphrase was rejected, the correct passphrase unlocked the root, and Plasma started with all nine dev40 packages and a clean package audit. In a separate live session, the disk and its LUKS2 mapping stayed read-only, ext4 mounted with journal replay disabled, and a test document copied to a second disk matched its original SHA-256. The wrong-passphrase message overlapped the retry field, so the encrypted profile remains under review. [Encrypted install and recovery](https://github.com/levkev/FluffyOS/issues/114), [Plymouth retry defect](https://github.com/levkev/FluffyOS/issues/119)

All 17 package tests passed. The isolated signed APT repository upgraded all nine dev39 packages to dev40, verified both release signatures, refreshed the index twice and rejected an unrelated signing key. [Signed repository](signed-repository.md)

The offline guide supports Tab through its search results, Enter or Space to open the selected article, and focus restoration on return. At 800 × 600, the view scrolled to reveal the focused result. Orca sent the expected control names to Speech Dispatcher. The installed guest produced a nonzero PCM capture through emulated HDA during the keyboard and Orca checks. Spoken-word intelligibility and physical audio remain unverified. [Keyboard fix](https://github.com/levkev/FluffyOS/pull/109), [screen-reader qualification](https://github.com/levkev/FluffyOS/issues/107)

Physical boot, native performance, signed-in Steam and public distribution decisions remain open. [Test matrix](test-matrix.md), [distribution review](distribution-review.md)

## Dev39

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev39-amd64.iso` |
| SHA-256 | `6004754138808d75ee03aef40e69b29d4e5ee007d9313ce4626027e0587dee6e` |
| Build checkout | `ea822a0d4c301fa6cdb82946d9aca95b9e8b786a` |
| Base | Kubuntu 26.04.1 LTS, Resolute, amd64 |
| Kernel in media | Linux 7.0.0-30-generic |
| Inventory | 2,302 installed Debian packages and 10 distinct bundled Snap payload hashes |

The local review bundle contains the exact ISO, build inputs, the nine FluffyOS packages, filesystem manifest, Debian and Snap inventories, corresponding source and verification evidence. The image passed its SHA-256 and every media checksum, retained the signed Kubuntu EFI and kernel files byte-for-byte, and passed the sanitization check. [Image qualification](https://github.com/levkev/FluffyOS/issues/104)

All 17 package tests passed. A fresh account showed Files, Firefox and Fluffy Hub in the dock, and opened the Hub from its pin. Creating a dock in a separate guest with native Steam installed added its launcher. An existing custom pin list and its dock ID survived the dev38-to-dev39 upgrade. [Default dock fix](https://github.com/levkev/FluffyOS/pull/105)

The exact ISO reached the live desktop in QEMU under Secure Boot with integrity lockdown. Its separate safe graphics boot entered Plasma with `nomodeset`.

The normal offline installer created a FAT32 EFI partition and an ext4 system partition on a blank 40 GiB VirtIO disk. A cold boot with the ISO detached reached the branded sign-in and Fluffy Neon on Wayland. The installed system kept the intended dock pins and all nine dev39 packages, and `dpkg --audit` returned no findings. Fluffy Hub opened from the dock, all six routes rendered on Wayland, and an unsupported route exited with status 1.

The isolated signed APT repository upgraded all nine dev38 packages to dev39, verified both release signatures, refreshed the index twice and rejected access using an unrelated signing key. [Signed repository](signed-repository.md)

Physical boot, native performance, signed-in Steam and public distribution decisions remain open. [Test matrix](test-matrix.md), [distribution review](distribution-review.md)

## Dev38

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev38-amd64.iso` |
| SHA-256 | `eb3db11d110b3519d9495b09f6ce63f97ccef94fc46740d6c4bd1a0d99fa9b84` |
| Build checkout | `d4a56e89ff0c6b6b659701cfa55592156664be35` |
| Base | Kubuntu 26.04.1 LTS, Resolute, amd64 |
| Kernel in media | Linux 7.0.0-30-generic |
| Inventory | 2,302 installed Debian packages and 10 distinct bundled Snap payload hashes |

The internal review bundle contains the exact ISO, build inputs, all nine FluffyOS packages, the filesystem and package inventories, corresponding source and test evidence. The staged ISO and packages match their recorded SHA-256 digests. Every media checksum and sanitization check passed. The signed EFI files and kernel match the pinned Kubuntu base byte-for-byte. [Image qualification](https://github.com/levkev/FluffyOS/issues/100)

All 17 package tests passed. The packaged desktop restored the original card rectangle when undoing a 76 px left dock in Studio. A separate trial verified that a manual card move kept its desktop-grid position through Undo. The default composition and six Hub routes also passed. [Dock Undo fix](https://github.com/levkev/FluffyOS/pull/99)

The exact ISO reached the live desktop under Secure Boot in QEMU TCG with integrity lockdown. A separate QEMU WHPX safe graphics boot reached the live desktop with `nomodeset`.

The normal offline installer created a 300 MiB FAT32 EFI partition and an ext4 system partition on a blank 40 GiB VirtIO disk. The installed system booted from that disk with the optical drive empty and reached Fluffy Neon on Wayland. All nine dev38 packages were present, the installer commands had been removed, and the package audit was clear. The six Hub routes rendered on Wayland and an unsupported route exited with status 1.

The isolated signed APT repository verified both signatures, refreshed twice, upgraded all nine dev37 packages to dev38, and refused the repository with an unrelated key. An i386 executable also loaded the native 32-bit Vulkan runtime on the Kubuntu test guest and completed a Mesa llvmpipe graphics queue submission. [Signed repository](signed-repository.md), [Vulkan runtime](https://github.com/levkev/FluffyOS/pull/101)

Physical boot, native performance, signed-in Steam coverage and public distribution decisions remain open. [Test matrix](test-matrix.md), [distribution review](distribution-review.md)

## Dev37

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev37-amd64.iso` |
| SHA-256 | `8c0e0acea26ee281fe82e17426842e1ca47efb90b29eb19598daee9a00b3bca4` |
| Build checkout | `671cedcff2ef340f1eef5f643f98a4e146a1ba92` |
| Base | Kubuntu 26.04.1 LTS, Resolute, amd64 |
| Kernel in media | Linux 7.0.0-30-generic |
| Inventory | 2,302 installed Debian packages and 10 distinct bundled Snap payload hashes |

The local review bundle contains the exact ISO, build inputs, nine FluffyOS packages, package and Snap inventories, corresponding source and verification evidence. Every media checksum passed. The signed EFI components and kernel match the pinned Kubuntu base byte-for-byte. The image passed sanitization and the nine staged package binaries match the build input hashes.

All 17 package tests passed. In Plasma Wayland at 1280 × 800, the Studio layout with a 76 px left dock and the Midnight Stealth profile import kept the desktop composition on-screen. Restoring the previous profile restored the Neon palette, wallpaper, bottom dock and card placement. The standalone dock Undo action restored the panel and left the cards visible with a wider right margin. [Work-area fix](https://github.com/levkev/FluffyOS/pull/94), [dock Undo follow-up](https://github.com/levkev/FluffyOS/issues/96)

The exact image reached the live Fluffy Neon desktop under Secure Boot in QEMU TCG. The console reported Secure Boot enabled and integrity lockdown. A separate WHPX boot reached the live desktop through the safe graphics entry with `nomodeset`. [Image qualification](https://github.com/levkev/FluffyOS/issues/95)

The normal offline installer created a 300 MiB FAT32 EFI partition and an ext4 system partition on a blank 40 GiB VirtIO disk. With an empty optical drive, a cold boot reached branded sign-in and Fluffy Neon on Wayland. All nine dev37 packages were present, the live installer commands were absent, and `dpkg --audit` returned no findings. The six Hub routes rendered on Wayland and the unsupported route exited with status 1.

An isolated signed APT repository upgraded all nine dev36 packages to dev37. It verified both release signatures, refreshed the index twice, passed the installed-package and dependency checks, and rejected a repository scoped to an unrelated key. [Signed repository](signed-repository.md)

Physical boot, native performance, signed-in Steam tests and public distribution decisions remain open. [Test matrix](test-matrix.md), [distribution review](distribution-review.md)

## Dev36

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev36-amd64.iso` |
| SHA-256 | `c9e725e1c78be239a8ba80f9e342bedbc47afd5d9cc9a24b05444930ea56ea77` |
| Build checkout | `a43218bf65ba509f5a7796079b754faa681bd5e2` |
| Base | Kubuntu 26.04.1 LTS, Resolute, amd64 |
| Kernel in media | Linux 7.0.0-30-generic |
| Inventory | 2,302 installed Debian packages and 10 distinct bundled Snap payload hashes |

The internal review bundle contains the exact ISO, input and output hashes, the nine FluffyOS Debian packages, the filesystem manifest, the Debian and Snap inventories, and the corresponding source archive with project patches and pinned Ubuntu sources. The image passed every media checksum and the sanitization checks. The kernel and signed EFI components match the verified Kubuntu base byte-for-byte.

All 17 package tests passed. In a disposable Plasma Wayland session, the System card stopped its CPU and RAM subscriptions in effective Gaming Mode and when the session was locked. Unlocking during a tracked KMines session left the readings paused until the game exited. In the dev35 game test, System Monitor continued to display CPU and RAM. [Gaming Mode verification](https://github.com/levkev/FluffyOS/pull/88), [screen lock verification](https://github.com/levkev/FluffyOS/pull/89)

An isolated signed APT repository upgraded all nine dev35 packages to dev36 and passed the installed-package and dependency checks. The test verified both release signatures, refreshed the index twice, and rejected the same repository when it was scoped to an unrelated key. [Signed repository](signed-repository.md)

The exact dev36 media reached the live Fluffy Neon desktop under Secure Boot in QEMU TCG. The console reported Secure Boot enabled and integrity lockdown. A separate QEMU WHPX boot via the safe graphics entry reached the live desktop with `nomodeset` on the kernel command line. The packaged Plymouth text theme rendered its FluffyOS title and progress dots when explicitly selected in a disposable live session. Automatic selection on hardware without a graphics path remains open.

Dev36 completed a normal, offline guided installation in QEMU WHPX on a blank 40 GiB VirtIO disk. The installer created a 300 MiB FAT32 EFI partition and an ext4 system partition. A cold boot with the optical drive empty reached branded sign-in and Fluffy Neon. All nine dev36 packages were installed, Calamares and the live installer prompt were absent, and `dpkg --audit` returned no findings. The six Hub routes passed their smoke checks and an unknown route was rejected. [Image qualification](https://github.com/levkev/FluffyOS/issues/90)

The matched QEMU WHPX run used three one-minute samples with KMines open in effective Gaming Mode and both card subscriptions paused. Median guest CPU was 0.32% of one vCPU and median process PSS was 1354.14 MiB. The virtual run covers desktop overhead in this configuration. Native game frame times and power measurements remain open. [Performance baseline](https://github.com/levkev/FluffyOS/pull/85)

The owner requested internal review. Physical GPU, display, controller, audio, frame-time and power qualification remain open. Code and artwork distribution terms and the public distribution route remain undecided. [Hardware qualification](https://github.com/levkev/FluffyOS/issues/55), [performance qualification](https://github.com/levkev/FluffyOS/issues/84), [distribution review](distribution-review.md)

## Dev34

| Item | Value |
| --- | --- |
| Image | `FluffyOS-0.1.0-dev34-amd64.iso` |
| SHA-256 | `b1a804c6214400b3a07bed7d3b872d00fb664f398479a8181fd12f775ecdfdf8` |
| Build checkout | `0a721061c6ae7f7a7713a7521cef2fbe46038bb1` |
| Base | Kubuntu 26.04.1 LTS, Resolute, amd64 |
| Kernel in media | Linux 7.0.0-30-generic |
| Inventory | 2,302 installed Debian packages and 10 distinct bundled Snap payload hashes |

The internal handoff includes the exact input hashes, media manifest, Debian source package names and versions, copyright file paths and Snap hashes. Regenerate the inventory in a disposable build VM after verifying the image checksum.

The handoff's `corresponding-source` directory contains the dev34 Git source archive and the pinned Ubuntu source packages for Calamares and the live chooser. The Git archive includes the patches and build helpers. The Ubuntu archives were verified against the SHA-256 digests in their source descriptors. Their descriptor hashes match the image build helpers. The directory includes its own `SHA256SUMS` file.

```sh
sudo bash tools/collect-image-inventory.sh FluffyOS-0.1.0-dev34-amd64.iso dev34-inventory
```

The dev34 image passed all media checksums. Its EFI binaries and kernel match the pinned base byte-for-byte. Its live initramfs retains the original prefix and adds the Plymouth archive. In QEMU with Secure Boot OVMF, this exact image showed the branded splash and reached Plasma. The live console reported Secure Boot enabled and integrity lockdown. The terminal summary ran as dev34 and the recovery guide was present. A separate UEFI boot via the safe graphics entry reached the live desktop with `nomodeset`.

Dev34 completed a guided UEFI ext4 install offline on a new 40 GiB VirtIO disk. With the ISO detached, the cold boot reached branded sign-in and Fluffy Neon Plasma. All nine dev34 packages remained installed. Calamares and the live installer prompt were absent, and the package audit was clear. An earlier image also qualified the installer-registered signed boot entry under Secure Boot. Recovery files copied from the Secure Boot live session matched the originals on the installed disk. [Installer evidence](https://github.com/levkev/FluffyOS/issues/67), [Plymouth evidence](https://github.com/levkev/FluffyOS/pull/76), [recovery evidence](https://github.com/levkev/FluffyOS/pull/78)

The Debian package series passed the saved-state upgrade, interrupted-update recovery and isolated signed APT tests. A separate dev34 VM booted the newer Ubuntu 7.0.0-48 kernel, then booted the retained 7.0.0-30 kernel through GRUB's **Advanced options** and reached the same Plasma desktop. In a disposable overlay, Breeze and Dolphin remained usable after removing the nine FluffyOS packages, and the document and Bottles fixture hashes matched. [Package upgrades](package-upgrades.md), [signed repository](signed-repository.md)

Physical GPU, display, controller and audio support, performance comparisons, and text-fallback readability on physical displays remain under qualification. Encryption and snapshot-based recovery require their own supported profiles. Public distribution depends on the source and artwork decisions in the distribution review. [Test matrix](test-matrix.md), [distribution review](distribution-review.md)
