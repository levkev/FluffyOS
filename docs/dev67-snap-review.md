# Snap evidence for the dev67 internal image

This review covers `FluffyOS-0.1.0-dev67-amd64.iso` with SHA-256 `777d1d53eeedf9239972d7d999294ee1b3987c96d243817cdf0d91c5e0d5a2bd`. Snapd validated the seed read from the mounted ISO. All ten payloads matched `snap-licenses.tsv` by name, revision, version and SHA-256, and the signed seed assertions by revision, byte size and SHA3-384.

The internal handoff stores the seed, revision assertions, embedded metadata and candidate notice files under `verification/snap-review/`. Eight payloads included both a Snapcraft recipe and a build manifest. The two top-level declarations were MIT for `mesa-2404` revision 1839 and GPL-3.0 for `snapd` revision 27710. The filenames in the notice index are leads for further review because the scan can include icons and cannot establish component coverage.

| Payload without a top-level declaration | Embedded evidence and public source references |
| --- | --- |
| `bare` 5 | The sole regular file is `meta/snap.yaml`. [Canonical documents the empty base](https://ubuntu.com/docs/snapcraft/8/reference/bases/). |
| `core24` 1643 | The recipe, build manifest and Debian-style notices cover parts of the Ubuntu 24.04 base. Use the embedded manifest to trace the staged versions and [Canonical's core base repository](https://github.com/canonical/core-base) to trace the build. |
| `firefox` 8763 | The archived application notices include Mozilla licence pages and an OpenH264 notice. The metadata points to the [Firefox Snap recipe repository](https://github.com/canonical/firefox-snap). Mozilla provides [upstream Firefox 154.0 source](https://ftp.mozilla.org/pub/firefox/releases/154.0/source/). |
| `gnome-46-2404` 164 | The metadata links to the [GNOME SDK build branch](https://github.com/ubuntu/gnome-sdk/tree/gnome-46-2404). The archived recipe and manifest help trace staged components, and the filename scan found notices for Python, Automake and Libtool. |
| `gtk-common-themes` 1535 | The reported version identifies [recipe commit 442e511](https://github.com/ubuntu/gtk-common-themes/commit/442e511). The embedded recipe references separately staged themes, with archived notices for Humanity and elementary-xfce. |
| `gtk-theme-breeze` 8 | The archived recipe and manifest identify the package inputs. The filename scan found no notice candidates. The [Snap listing](https://snapcraft.io/gtk-theme-breeze) identifies KDE as publisher, and [Breeze GTK](https://github.com/KDE/breeze-gtk) provides upstream source. |
| `icon-theme-breeze` 5 | The six `license.svg` matches are action icons. The [Snap listing](https://snapcraft.io/icon-theme-breeze) identifies KDE as publisher, and [Breeze Icons](https://github.com/KDE/breeze-icons) provides upstream source. |
| `thunderbird` 1228 | The embedded recipe, build manifest and notice files supplement the [upstream Thunderbird 154.0 release archive](https://releases.mozilla.com/pub/thunderbird/releases/154.0/). |

## Core24 source index

The exact `core24` revision 1643 contains `usr/share/snappy/dpkg.list` with 261 installed package entries. The handoff records this list and looks up each binary name, version and architecture against the signed public Noble, Noble Updates and Noble Security indexes from the Ubuntu archive snapshot on 10 April 2026 at 04:01:14 UTC. It matches 259 binary entries to their exact source versions and preserves 170 distinct source descriptors whose SHA-256 values matched the signed indexes. The two OpenSC packages with version `0.25.0~rc1-1ubuntu0.2+esm1` had no match in those public indexes. [Ubuntu Snapshot Service](https://snapshot.ubuntu.com/)

The files under `verification/snap-source-index/` include the signed release files, verified index hashes, package-to-source table, source descriptors, and eight embedded Snap build-job URLs. The internal archive `corresponding-source/core24/core24-1643-ubuntu-source.tar` contains all 369 files named by the 170 matching source descriptors. Each member matched its descriptor's SHA-256. The archive keeps the original filenames beside each `.dsc`, and a disposable Kubuntu VM extracted the bundled Bash, glibc and systemd packages with `dpkg-source -x` and confirmed their source versions.

## GTK Common Themes source bundle

For `gtk-common-themes` revision 1535, the embedded build manifest names 14 upstream theme inputs. Ten identify full Git commits, and four identify upstream tags or tag-based archives. The handoff keeps those 14 source archives and the packaging recipe at commit `442e5113305a4d41e2edf0a9b55ec2a70b403176`. The source table records the current commit resolution for each tag. [Recipe commit](https://github.com/ubuntu/gtk-common-themes/commit/442e511)

The manifest lists six staged Debian binaries and two Ubuntu MATE packages fetched by URL. All eight exact name, version and architecture records matched signed Focal indexes from 2 March 2023 at 00:00 UTC. The six corresponding Debian source versions supplied 15 files, each verified against the SHA-256 in the signed archive indexes. A Kubuntu VM extracted all six with `dpkg-source -x`, checked each source and version in its changelog and retained its Debian copyright notice. The guest lacked the keys for the individual uploader signatures. The archive signatures and checksums authenticate the retained files. [Ubuntu Snapshot Service](https://snapshot.ubuntu.com/)

The internal archive `corresponding-source/gtk-common-themes/gtk-common-themes-1535-source.tar` contains all 30 verified source members. The source tables, signed Focal release indexes, original Snap metadata, Debian notices and extraction log are under `verification/gtk-common-themes-source`. This records the public source inputs named by the embedded manifest. A bit-for-bit rebuild, the remaining Snap source gaps and [distribution approval](https://github.com/levkev/FluffyOS/issues/79) remain open. [Snap review issue](https://github.com/levkev/FluffyOS/issues/293)

## Firefox and Thunderbird source inputs

The embedded Snap recipes identify Mozilla's 154.0 build 1 for Firefox revision 8763 and build 2 for Thunderbird revision 1228. Each retained source archive matched the SHA-512 in its build's signed checksum index and passed detached-signature verification. Both checks used Mozilla's signing subkey `827E658608679618CD349F93678E455D76767AA3`, under primary key `14F26682D0916CDD81E37B6D61B7B526D98F0353`. [Firefox build 1 source](https://archive.mozilla.org/pub/firefox/candidates/154.0-candidates/build1/source/) · [Thunderbird build 2 source](https://archive.mozilla.org/pub/thunderbird/candidates/154.0-candidates/build2/source/) · [Mozilla signing-key notice](https://blog.mozilla.org/security/2026/08/10/updated-gpg-key-for-signing-firefox-and-thunderbird-releases/)

A disposable Kubuntu guest read both Snaps from the dev67 image and confirmed their handoff SHA-256 values. The Firefox application and platform source stamps and the Thunderbird application source stamp match Mozilla's candidate build records. Thunderbird's platform source stamp matches the Gecko revision pinned in `comm/.gecko_rev.yml` inside its signed source archive. The Snap build IDs differ from the upstream candidate build IDs.

### Packaging and language packs

The Launchpad records identify both packaging checkouts and Store revisions. The embedded recipes matched the archived commits byte for byte. Each Snap read from the ISO matched its handoff SHA-256, seed assertion SHA3-384 and build log SHA-512.

| Snap | Launchpad build | Packaging commit | Language packs | Staged Ubuntu packages |
| --- | --- | --- | ---: | ---: |
| Firefox 8763 | [3245119](https://launchpad.net/~mozilla-snaps/firefox/+snap/firefox-snap-stable/+build/3245119) | [659a47f](https://github.com/canonical/firefox-snap/commit/659a47f45dd7ad6a3c85d42545f5ff093b81cc77) | 103 | 33 |
| Thunderbird 1228 | [3251280](https://launchpad.net/~desktop-snappers/+snap/thunderbird/+build/3251280) | [8994bd2](https://github.com/ubuntu/thunderbird/commit/8994bd233d077f5d84d2791bd7bd5e64807c736d) | 66 | 27 |

The Kubuntu guest verified Mozilla's signatures on both candidate checksum lists. Every embedded XPI matched its `linux-x86_64/xpi/` entry by SHA-512, passed ZIP integrity checks and declared the expected locale. The lists and payloads contained the same set of locales for each application. [Firefox checksums](https://archive.mozilla.org/pub/firefox/candidates/154.0-candidates/build1/SHA512SUMS) · [Thunderbird checksums](https://archive.mozilla.org/pub/thunderbird/candidates/154.0-candidates/build2/SHA512SUMS)

### Translation source revisions

The signed 154.0 source archives contain the translation revisions in `browser/locales/l10n-changesets.json` for Firefox and `comm/mail/locales/l10n-changesets.json` for Thunderbird. Both maps matched the copies retrieved at the source stamps recorded in the installed applications. Thunderbird also contains the same browser map as Firefox.

| Application | Linux translation revision | Translated locales | Files verified |
| --- | --- | ---: | ---: |
| Firefox | [25feb12](https://github.com/mozilla-l10n/firefox-l10n/commit/25feb12abf0f49b24210a9a6b76dcd4bca9d05bb) | 102 | 45,832 |
| Thunderbird | [e5009cd](https://github.com/thunderbird/thunderbird-l10n/commit/e5009cdea4167987dc2a94fc6754c5b9661c635b) | 65 | 24,596 |

Each Linux package set adds an `en-US` pack for the base language. The maps also list `ja-JP-mac`, which targets macOS. After accounting for these differences, every translated Linux locale had a source directory at the recorded revision.

The offline check hashed each raw Git commit and reconstructed its root tree from the translation archive using paths, file contents and executable flags. Both trees matched. The commits are unsigned. This verifies the source revisions and leaves byte-for-byte XPI reproduction open.

Keep the following folders beside `dev67/`. Run `sha256sum --strict --quiet -c SHA256SUMS` in each folder. Then run `python verify.py` from `dev67-mozilla-commits/` with Python 3.14 and bsdtar available as `tar`. The check reads the retained release sources and translation archives without contacting GitHub.

| Companion folder | SHA-256 of SHA256SUMS |
| --- | --- |
| `dev67-mozilla-l10n/` | `4c0843cf7de1e05c8845029e4c0357398a7e79e35547a49d44b8968a37827bdf` |
| `dev67-mozilla-commits/` | `45fcef42ef26a8f3f204571d3b2a021510cbb6dd3ff38f83c9b2205800ec0ffb` |

### Language pack contents

The 169 language packs contained 65,901 Fluent, DTD and properties files outside the English base locale. After removing comments and blank lines and normalising line endings, 38,389 files matched at least one source candidate. Of these, 131 had multiple candidates. The following checks cover the other 27,512 files.

| Format | Files | Comparison with locale sources and packaged English |
| --- | ---: | --- |
| Fluent | 18,142 | 12,487 matched local message blocks, 3,953 were empty and 1,675 matched English bytes or blocks. The remaining 27 Japanese files needed syntax comparison. |
| DTD and properties | 9,370 | 4,699 matched local entries, 3,721 combined local and English entries and 821 matched English entries. The remaining 129 properties files needed further checks. |

In the Japanese files, 1,469 of 1,470 packaged entries matched the source syntax trees after excluding comments and positions. Thunderbird’s IRC message `message-whois-entry` begins with four nonbreaking spaces in both versions. The pack uses a string literal where the source uses a text element.

Of the 129 properties files, 15 matched subsets of English entries with tied source candidates. In the other 114 files, joining continued lines and expanding Unicode escapes accounted for all 133 differing values. Of these, 106 matched English alone, 19 matched the locale alone and eight matched both.

These comparisons cover packaged entries. They leave source attribution for ties, fallback selection, runtime rendering and reproducible builds open.

Keep these folders beside the translation archives. Compare each manifest digest with the table, then run `sha256sum --strict --quiet -c SHA256SUMS` inside each folder. To replay the checks, follow the folder READMEs in table order using scratch copies and preserving the sibling layout.

| Companion folder | SHA-256 of SHA256SUMS |
| --- | --- |
| `dev67-mozilla-members/` | `1115b2029148d9fba96c5ab497ebac0c8d583f4c31eb668fa1dcbb55824b9c28` |
| `dev67-mozilla-fallback/` | `edd1522a597f902f0f576299077ed3016a0cfb14a7eaec52ed0f725d9ec27aba` |
| `dev67-mozilla-legacy/` | `cd7a5d6566b98beecc0a8ac30df6b91048d52248867a747ad603e8497a8e18e6` |
| `dev67-mozilla-values/` | `a3ab70db46289884c5c2d6166fd2b9c7f102a9ef09ab1fc4d9df264b051cdfdd` |
| `dev67-mozilla-ja/` | `08ce265c1cf002eb18d4d638e75cfa71e051e5fa7ffb455994c395146bc05713` |

### Ubuntu packages and additional build inputs

The guest checked the signed Noble indexes at the two build request times, 14 August 2026 at 07:45:11 UTC and 19 August 2026 at 14:00:14 UTC. The manifests and logged Ubuntu downloads together identified 544 distinct Debian package hashes. All downloads matched. The logs include build tools and packages downloaded separately, including 73 Hunspell packages per build.

The comparison found 178 regular files in Firefox and 406 in Thunderbird with identical content in those packages, including all 144 regular dictionary files in each Snap. It accounted for Thunderbird moving `gpg` to `real-gpg` and checked the replacement wrapper against the packaging commit. File matches alone cannot establish which package supplied a file when multiple packages have identical contents.

The handoff covers 304 Ubuntu source descriptors and their 677 associated files. It reuses 136 source sets from the GNOME review and adds 168. The guest extracted 79 source sets selected from the staged packages, dictionaries, file matches and Firefox's separately fetched Kerberos source. All changelog versions matched. The Firefox patch applied to `krb5` version `1.20.1-6ubuntu2.8` with zero fuzz. The signed indexes authenticate the descriptors. The guest could not verify the individual uploader signatures.

### Internal evidence and limits

The Mozilla source archives, detached signatures and packaging commits are under `corresponding-source/firefox-snap-8763/` and `corresponding-source/thunderbird-snap-1228/`. The additional Ubuntu sources, [dump_syms checkout](https://github.com/mozilla/dump_syms/commit/01b3559d5b3692e731d768d94e2eef42984c737b) and [cbindgen 0.29.4 crate](https://crates.io/crates/cbindgen/0.29.4) are under `corresponding-source/mozilla-dependencies/`.

Under `verification/mozilla-snap-sources/`, `moz-evidence.tar.gz` contains the publisher records, signed release metadata, verification scripts and logs. Use `source-bundles.tsv` to locate reused source sets, `all-source-files.tsv` for hashes and `deb-file-map.tsv` for file comparisons. Each application's `language-packs.tsv` records the locale, version, path and verified digest.

The checks cover the packaged translations and recorded inputs. Remaining transitive dependencies, reproducible Snap builds and redistribution approval remain open. [Source review #293](https://github.com/levkev/FluffyOS/issues/293) · [Distribution approval #79](https://github.com/levkev/FluffyOS/issues/79)

## Breeze GTK and Breeze Icons source records

A disposable Kubuntu guest read both Breeze Snaps directly from the dev67 ISO and matched their SHA-256 values against the handoff. The extracted records list the payload files, theme indexes and available build metadata.

The embedded manifest for `gtk-theme-breeze` revision 8 names KDE job 4149979. Its pipeline identifies packaging commit `9c24e8c8c35aa43ce090defec0c6f30ee136a0f1`. The archived commit contains both helper scripts and a byte-identical copy of the embedded `snapcraft.yaml`. The published job has no trace, and the embedded recipe copies GTK assets from `qt-common-themes-sdk/current` without recording a store revision. The handoff retains the SDK recipe from public pipeline 1188844 as a traceable lead. Its Breeze GTK input follows the `Plasma/6.6` branch. [KDE build job](https://invent.kde.org/neon/snap-packaging/gtk-theme-breeze-snap/-/jobs/4149979) · [Packaging pipeline](https://invent.kde.org/neon/snap-packaging/gtk-theme-breeze-snap/-/pipelines/1191350) · [SDK pipeline](https://invent.kde.org/neon/snap-packaging/qt-common-themes-sdk/-/pipelines/1188844)

The `icon-theme-breeze` revision 5 payload declares version 1.3 and contains four theme indexes for Breeze, Breeze Dark, Breeze Light cursors and Breeze cursors. The public packaging history goes from version 1.2 to 1.5. The latest public pipeline before the signed revision 5 assertion used a version 1.2 recipe that names `kf6-core22` for the icons and `qt-common-themes-sdk` for the cursors. The handoff retains this historical recipe as a lead. The version 1.3 packaging checkout and exact SDK inputs remain unresolved. [Public packaging history](https://invent.kde.org/neon/snap-packaging/icon-theme-breeze-snap/-/commits/master) · [Historical packaging pipeline](https://invent.kde.org/neon/snap-packaging/icon-theme-breeze-snap/-/pipelines/798108)

The internal handoff keeps the three packaging archives under `corresponding-source/breeze-snaps/` and the payload verification and publisher records under `verification/breeze-snap-sources/`. Full corresponding-source coverage and redistribution approval remain open. [Snap review issue](https://github.com/levkev/FluffyOS/issues/293) · [Distribution approval issue](https://github.com/levkev/FluffyOS/issues/79)

## GNOME 46 runtime and SDK source records

A disposable Kubuntu guest read `gnome-46-2404` revision 164 directly from the dev67 ISO and matched its SHA-256 to the internal handoff. The Snap version `0+git.b31ceab-sdk0+git.f0723a0` identifies runtime commit `b31ceab228424a89d48a7c1c9c08ba46a3ab3a66` and SDK commit `f0723a01b0e0bbd823e67da70654d1c50f45edae`. The runtime archive's `snap/snapcraft.yaml` matches the embedded recipe byte for byte. The handoff keeps both Git archives, including the SDK patches. [Runtime commit](https://github.com/ubuntu/gnome-sdk/commit/b31ceab228424a89d48a7c1c9c08ba46a3ab3a66) · [SDK commit](https://github.com/ubuntu/gnome-sdk/commit/f0723a01b0e0bbd823e67da70654d1c50f45edae)

The embedded `primed-stage-packages` list contains 335 name and version entries. Each matched an amd64 or architecture-independent binary record and an exact source version in the signed Noble, Noble Updates and Noble Security indexes at the build-request timestamp, 15 June 2026 at 07:35:44 UTC. The handoff retains 223 distinct source descriptors verified against those indexes. All 470 distinct files named by the descriptors were retrieved and matched their descriptor's SHA-256. A disposable Kubuntu guest extracted Fontconfig, GLib and GTK 3 samples with `dpkg-source -x` and confirmed their source versions. The guest lacked the keys for the individual uploader signatures. The signed Ubuntu indexes authenticate the descriptors and their file checksums. [Ubuntu Snapshot Service](https://snapshot.ubuntu.com/) · [Embedded Launchpad build link](https://launchpad.net/~desktop-snappers/+snap/gnome-46-2404/+build/3181790)

### SDK revision 187 on amd64

[Launchpad build 3178590](https://launchpad.net/~desktop-snappers/+snap/gnome-46-2404-sdk/+build/3178590) uploaded SDK commit `f0723a0` as revision 187. In a disposable Kubuntu 26.04 guest, Snapd accepted Canonical's assertion chain for that revision. The 654,409,728-byte download matched the signed SHA3-384 and the [SDK build log](https://launchpad.net/~desktop-snappers/+snap/gnome-46-2404-sdk/+build/3178590/+files/buildlog_snap_ubuntu_noble_amd64_gnome-46-2404-sdk_BUILDING.txt.gz) SHA-512. The embedded SDK recipe matched the archived commit byte for byte. Revision 190 is the riscv64 build.

The [runtime build log](https://launchpad.net/~desktop-snappers/+snap/gnome-46-2404/+build/3181790/+files/buildlog_snap_ubuntu_noble_amd64_gnome-46-2404_BUILDING.txt.gz) records the upstream SDK version `0+git.f0723a0` and a SHA-512 matching the runtime on the ISO. The [runtime recipe](https://github.com/ubuntu/gnome-sdk/blob/b31ceab228424a89d48a7c1c9c08ba46a3ab3a66/snap/snapcraft.yaml) selects the candidate channel. The log omits the installed revision number, so historical channel selection remains unconfirmed.

| Regular files in the runtime | Count |
| --- | ---: |
| Same path and SHA-256 in SDK 187 | 12,169 |
| Same path with different bytes | 10 |
| Path absent from the SDK's regular files | 3,719 |

The ten differences comprise three Snap metadata files, four caches, `gtk-update-icon-cache` and two pkg-config files. The comparison excludes symlinks. Of the 12,169 matching files, 7,831 also matched a file at the same path in an exact Ubuntu package listed by the SDK.

### Source coverage and remaining gaps

The SDK manifest listed 826 staged packages. All 826 binary downloads and 367 distinct source descriptors matched the signed Noble indexes at the SDK build request on 12 June 2026 at 19:00:13 UTC. The runtime already covered 163 of those source sets. The handoff adds the other 204 descriptors and their 450 files. The guest extracted bzip2, Expat and libarchive and confirmed their versions. Individual uploader signatures remained unverified.

All 55 Git source URLs and tags matched the SDK manifest. The handoff includes their current tag targets, six pinned submodules and two candidate runtime sources. The archive check compared 54,099 tracked entries with Git and retained 19 original blobs separately for entries omitted or changed on export. Historical tag positions remain unconfirmed. The [desktop integration candidate](https://github.com/canonical/snapcraft-desktop-integration/commit/aa504fd5aab040b465caa48a9098d59eab990052) reproduced both launcher scripts byte for byte. Neither its exact checkout nor the [GPU cleanup checkout](https://github.com/canonical/gpu-snap/commit/369daaaf0fee104b6b0a06ea56835aa1e3f0c04c) is pinned in the runtime recipe.

### SDK build tools and Rust dependencies

The SDK 187 log identifies rustc 1.96.0 and the default Linux x86-64 profile. The six components inferred from that profile matched the release manifest. GnuPG verified the manifest and compiler source signatures against the downloaded Rust key `108F66205EAEB0AAA8DD5E1C85AB96E6FA1BE5FE`. Key ownership was not independently certified. The archived rustup 1.29.0 installer matched its checksum. The script in the tagged source matched the separately downloaded tagged script, but the log gives no digest for the historical response from `sh.rustup.rs`.

The PyYAML 6.0.3 and pyelftools 0.33 wheel filenames appear in the log. Both wheels and their source distributions matched PyPI sizes and hashes. The two wheel inventories covered 81 hashed files.

The publisher ran `cargo install cargo-c --locked`. The cargo-c 0.10.23+cargo-0.97.1 archive matched its registry checksum and all 454 dependencies matched its lockfile. The librsvg 2.61.1 lockfile added 348 registry references, including 56 shared with cargo-c, plus eight local workspace entries. Together, the 747 distinct registry archives and workspace records account for all 526 distinct download pairs and 515 distinct compilation pairs matched by package name and version in the Rust log. Four compiled packages came from the librsvg workspace.

A lockfile can include unused and platform-specific inputs. These counts do not establish which tools shipped on the ISO. Historical downloads, unlogged inputs, build reproducibility and redistribution terms remain open under [source review #293](https://github.com/levkev/FluffyOS/issues/293) and [distribution review #79](https://github.com/levkev/FluffyOS/issues/79).

#### Verify the companion folders

Keep these three folders beside `dev67/` on the internal review drive. Their manifests are separate from `dev67/handoff.sha256`. The librsvg checks read shared archives from the cargo-c folder.

| Folder | Entries | SHA-256 of SHA256SUMS |
| --- | ---: | --- |
| `dev67-sdk-tools` | 30 | `56b0b872b530864e5cebdc21f3a6729e70ae9e98a1755c9de7dde05908dae67e` |
| `dev67-cargo-c` | 461 | `a30e3fe353ffae94274a7bb276fbcd4c0dd35abbd512793d505e410b539311a1` |
| `dev67-librsvg` | 299 | `f4721ac7982bd49f4b5de8d2d7362090eb9485a7712bcf174c16f58d426d7db4` |

From the parent directory in Linux or MSYS2, compare the printed digests with the table. Each check also verifies the files listed in that folder. To regenerate inventories offline, follow each folder’s README in a scratch copy.

```sh
for dir in dev67-sdk-tools dev67-cargo-c dev67-librsvg
do
    (cd "$dir" && sha256sum SHA256SUMS && sha256sum --strict --quiet -c SHA256SUMS) || exit 1
done
```

### Internal evidence

Under `corresponding-source/gnome-46-2404-164/`, each Ubuntu source directory keeps its original `.dsc` beside the files needed by `dpkg-source -x`. The 223 runtime sets are in `ubuntu-staged/` and the 204 additional SDK sets are in `sdk-ubuntu-extra/`. The Git archives and supplemental objects are in `sdk-upstream/`.

Under `verification/gnome-snap-sources/sdk-187/`, `publisher/` contains the Store and Launchpad records, logs and assertions. `guest-evidence.tgz` contains the embedded metadata, launcher scripts and comparison table. `sdk-apt.tgz` holds the signed releases, index records and verified descriptors. `apt-compare.tgz` records the package comparisons. The internal manifest `handoff.sha256` covers these files and the SDK payload.
