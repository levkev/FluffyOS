# FluffyOS distribution review

The development images are for internal testing. Public distribution terms for the original source and artwork remain pending in the Debian package notice.

## Project artwork

| Material | Origin and use | Review |
| --- | --- | --- |
| Supplied wolf-and-star logo | Owner-provided reference adapted into the Plasma identity, application icons, greeter, live chooser, installer and Plymouth watermark. | Confirm the terms for the original and its adaptations. [Asset inventory](../config/design-reference-manifest.json) |
| ANSI wolf and star | Owner-provided reference. The terminal package uses a compact rendition of that file. | Confirm the terms for the original and the packaged rendition. [Terminal assets](../assets/README.md) |
| Desktop concept and memes | Owner-provided design references, including the terminal framing in the second meme. | Kept in the source tree for design review. [Supplied assets](../assets/README.md) |
| Preset wallpapers | Twelve owner-supplied PNGs used by Fluffy Neon, Cyber Ice, Sakura Night, Midnight Stealth, Light and Forest Green. | Confirm distribution terms for the originals and the three lossless WebP copies. [Artwork provenance](design/preset-wallpapers.md) |

## Base image and modified packages

The pinned Kubuntu ISO supplies the amd64 system, upstream package notices, Linux kernel and signed boot components. The image build records the ISO and package hashes and keeps the underlying distribution identification. The installed system continues to use the Ubuntu archive for base updates. [Base manifest](../config/base-manifest.json), [image recipe](live-image.md)

Calamares, the common Ubuntu installer settings and the Kubuntu installer prompt are rebuilt from pinned Ubuntu source descriptors and separate patches. Retain complete corresponding source, notices and build instructions for the versions distributed. The build helpers verify the source descriptor hashes. [Calamares helper](../tools/build-live-installer.sh), [settings helper](../tools/build-live-settings.sh), [chooser helper](../tools/build-live-chooser.sh)

The Software Properties build uses a pinned Ubuntu source descriptor and a local Qt patch. Retain the verified Ubuntu source archive, package notices and FluffyOS patch with any image containing the rebuilt packages. [Software Properties helper](../tools/build-image-software-properties.sh)

Canonical’s policy lists Ubuntu and Kubuntu as trademarks and describes how modified images may be distributed. Review the policy against the exact planned image, including remaining Kubuntu identifiers, and establish the approved distribution route before publication. Individual package licenses also apply. [Canonical intellectual property policy](https://canonical.com/legal/intellectual-property-policy)

Record notices and source availability for all binaries in the final media manifest. The base image includes Snap payloads, which need their own inventory and review. Steam, Heroic, Bottles and proprietary game payloads use their respective installation channels. Compare the image and its package inventory with those requirements before sharing it.

Use the internal candidate bundle's `licenses.tsv` to locate the full notice in `license-notices.tar.gz`. For a DEP-5 notice, the listed expressions help locate relevant terms. Review the notice itself to see which files the terms cover. [Inventory procedure](live-image.md)

For Snaps, `snap-licenses.tsv` ties each embedded declaration to an exact payload hash and revision. A blank declaration needs manual review. Review staged components and their sources before approving redistribution. [Dev67 Snap evidence](dev67-snap-review.md)

## Dev69 Snap seed

For [#540](https://github.com/levkev/FluffyOS/issues/540), a Kubuntu VM mounted the [dev69 ISO](internal-candidate.md#dev69-image) and its SquashFS root read-only. Snapd accepted the seed with `snap debug validate-seed`. Each of the ten installed Snap files matched its seed copy byte for byte. The collector checked the payload hashes against `snap-licenses.tsv`, verified the Snap IDs, names, revisions, sizes and SHA3-384 digests against the assertions, and compared the embedded metadata with the inventory.

All 288 files in the new evidence archive matched the dev68 collection by path and SHA-256, including the 13 seed assertion files. Eight top-level licence declarations are still blank. The [component notice and source review](https://github.com/levkev/FluffyOS/issues/293) remains open. The image stays internal.

From `release-review/dev69-snap-review/`, verify the seven companion files and repeat the comparison. Keep `../dev68-snap-review/evidence.tar.gz` and `../dev69/snap-licenses.tsv` alongside the review. This checks the retained results without mounting the ISO or rerunning Snapd.

```sh
printf '%s  %s\n' ecdff3f9cd5cb3c30087e929e374b85b0b7a7bd875892ae212c2bb58a758949d review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict -c review.sha256 &&
  python3 compare.py
```

## Dev68 Snap seed

For [#380](https://github.com/levkev/FluffyOS/issues/380), a disposable Kubuntu guest mounted the [dev68 ISO](internal-candidate.md#dev68-image) and its SquashFS root read-only. Snapd accepted the seed with `snap debug validate-seed`. Each of the ten files under `/var/lib/snapd/snaps/` matched its counterpart under `/var/lib/snapd/seed/snaps/` byte for byte.

For every seed payload, the SHA-256 matched the dev68 inventory. The Snap ID, name, revision, byte count and SHA3-384 matched the declaration and revision assertions. The mounted payload's name, version and declared licence matched the inventory.

The [dev67 review](dev67-snap-review.md) applies to the same ten payloads. All 275 files from its embedded evidence archive matched the new collection by path and SHA-256. These comprise 236 distinct notice candidates, 36 metadata and assertion files, the seed YAML and two indexes. The new archive also retains 13 files from the seed assertions directory.

### Inspect the internal evidence

From `release-review/dev68-snap-review/`, check the seven companion files and repeat the archive comparison. Keep the dev67 handoff manifest and embedded evidence archive at their original relative paths. The companion sits outside the 372-file image list.

```sh
printf '%s  %s\n' 09e7b7d05e31463e5c9fdafeece91854ff74386a208610b9abb6bccb614f7605 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict -c review.sha256 &&
  python3 compare.py
```

The comparison checks archived evidence. It does not rerun Snapd. Eight top-level declarations remain blank. The filename scan can miss component notices and can include unrelated files. Review the [source and notice gaps](https://github.com/levkev/FluffyOS/issues/293) before any distribution decision.

### Core24 revision 1643

The [dev68 package check](https://github.com/levkev/FluffyOS/issues/382) read the Core24 Snap directly from the read-only ISO. Its `usr/share/snappy/dpkg.list` matched the [retained Core24 list](dev67-snap-review.md#core24-source-index) byte for byte. Matching by package, version and architecture kept separate entries for multiarch packages.

Of 261 installed entries, 259 resolved to embedded copyright files at 247 paths with 170 distinct hashes. The two unresolved paths have source notices in the internal review folder. The two packages without matching public source records are a different pair.

| Package | Finding | Evidence or remaining action |
| --- | --- | --- |
| `openssl` 3.0.13-0ubuntu3.9 | The copyright link points to `../libssl3/copyright`, which is absent. | `openssl.copyright` from the matching Debian source archive equals the embedded `libssl3t64` notice byte for byte. |
| `python3-debconf` 1.5.86ubuntu1 | Its documentation directory points to the absent `debconf` directory. | `python3-debconf.copyright` comes from the matching debconf source archive. |
| `opensc` and `opensc-pkcs11` 0.25.0~rc1-1ubuntu0.2+esm1 | Both notices are present. Neither binary version matched the selected public Ubuntu snapshot indexes. | Confirm the source and distribution route for this exact ESM version before release. |

The other 259 binary source mappings reference 170 distinct archived descriptors. Both fallback notices came from archives checked against their descriptors. These copies are external to the Snap. The check covers package documentation paths and source records. It does not establish licence coverage for every file.

From `release-review/dev68-core24-review/`, verify the nine internal records and regenerate `coverage.tsv` with Python 3.11 or later. Keep the sibling `dev68-snap-review/` evidence and the dev67 Core24 source archive and index in place. The final check compares the regenerated table with the pinned copy.

```sh
printf '%s  %s\n' 6de04ba245b5fa68e8310362f4f2bd5d12b26c30eca03362edc9f9a3f08d7393 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 reconcile.py &&
  sha256sum --strict --quiet -c review.sha256
```

### GNOME 46 runtime revision 164

The [staged package review](https://github.com/levkev/FluffyOS/issues/384) matched all 335 entries in the dev68 runtime's embedded `primed-stage-packages` list to the [Ubuntu snapshot records](dev67-snap-review.md#gnome-46-runtime-and-sdk-source-records). Each downloaded binary matched its indexed SHA-256 and its control file matched the package name, version and architecture. The coverage table links these entries to 223 archived source descriptors and 222 distinct copyright files.

Of the 335 packages, 334 supplied their own copyright file. The remaining package, `libpython3.12t64`, links through `libpython3.12-stdlib` to `libpython3.12-minimal`. Both additional packages matched version `3.12.3-1ubuntu0.13` from the same Noble Security snapshot. They appear in `supplement.txt` solely to resolve the link and are excluded from the staged count.

From `release-review/dev68-gnome-notices/`, verify the 228 companion files and check the mappings against the retained dev67 source index and descriptors with Python 3.11 or later.

```sh
printf '%s  %s\n' 8677a12cef8c6aafdb693669ee86e20273007a2d7fac160de701c3ee7631d757 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 verify.py
```

Use the `notice_sha256` column in `coverage.tsv` to find each original file under `notices/`. For a fresh collection, retain the adjacent dev68 Snap evidence and dev67 snapshot records. Run `fetch.py` then `collect.py` with network access and Python 3.14 with Zstandard support. The collection reads package archives without installing them.

This inventory follows the Ubuntu staging manifest. A package can contribute only some files to the final Snap. The table does not cover all upstream SDK components or establish distribution approval.

### GNOME SDK 187 and runtime file matches

The [SDK comparison](https://github.com/levkev/FluffyOS/issues/386) read 15,898 regular files from the GNOME 46 revision 164 Snap on the read-only dev68 ISO. Symlinks were excluded. SDK 187 is a [comparison build](dev67-snap-review.md#gnome-46-runtime-and-sdk-source-records). The historical runtime build log does not establish its exact SDK revision.

All 826 staged SDK binaries matched the retained Ubuntu snapshot hashes and control metadata. Their copyright files yielded 367 distinct notice hashes. Sixteen documentation paths needed four additional packages from the same snapshot and source versions. These were gcc-14-base, libtinfo6, python3 and python3.12. They supplied notices only and were excluded from the file comparison.

| Ubuntu package set | Packages with matches | Runtime files with equal path and SHA-256 |
| --- | ---: | ---: |
| SDK stage | 571 of 826 | 7,900 |
| Runtime stage | 265 of 335 | 7,257 |
| Both sets | | 3,609 |
| Either set, counted once | | 11,548 |

The 3,609 shared matches agreed on package name and notice hash. The SDK stage count includes the 7,831 files also identical in the SDK filesystem and 69 further direct matches to package contents. A match does not prove which build step supplied the file.

Of 4,350 unmatched runtime paths, 4,338 matched the SDK filesystem. Searching the two package sets by content alone found 78 paths with one possible package name and two with 14 possible names each. All 80 remain unresolved. The other 4,270 had no regular-file digest match in those packages.

From `release-review/dev68-sdk-notices/`, verify the 382 companion files and regenerate the comparison table using Python 3.11 or later. Keep the sibling dev67 and dev68-gnome-notices folders in place.

```sh
printf '%s  %s\n' a7b828088dacb88afd556c27a4bfe28f342f485a0787da1d71c762b0049a0a65 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

Use `file-map.tsv` to look up each runtime path, then read the notice by digest in the corresponding package set's `notices/` folder. The SDK package index is `coverage.tsv`. For unmatched paths, `other-paths.tsv` lists digest-only leads. The offline command rechecks archived evidence without fetching binaries or remounting the ISO.

### GNOME runtime data

[Issue #388](https://github.com/levkev/FluffyOS/issues/388) checked 3,474 of the 4,350 paths without a direct Ubuntu package match. All 3,474 matched the runtime by path and SHA-256.

| Runtime data | Files | How to reproduce the bytes |
| --- | ---: | --- |
| Tablet definitions and related data | 800 | Compare the corresponding files under libwacom 2.16.1 `data/`. |
| MIME database | 920 | Run the Ubuntu shared-mime-info 2.4-4 generator on its packaged XML in a clean directory. |
| Translation catalogs | 1,754 | Compile the retained PO inputs from 21 source components with gettext 0.21. Gettext 0.23.2 matched only 1,714 catalogs. |

The disposable Kubuntu VM ran both generators. In `comparison.tsv`, use `candidate_sha256` for source data, MIME outputs and gettext 0.23.2, and `noble_sha256` for gettext 0.21. Follow `inputs.tsv` for source paths and commits. The remaining 876 rows are marked `unexamined`. These comparisons leave the historical SDK revision and redistribution approval open.

From `release-review/dev68-gnome-data/`, keep the sibling `dev67/` and `dev68-sdk-notices/` directories in place. This checks the 49 evidence files and regenerates the comparison from saved hashes without rerunning the generators.

```sh
printf '%s  %s\n' 4dbedd4c77f1c0cb4c0c90e19091812756bfb07d6340237943964858173340f5 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### GNOME source archive comparison

[Issue #390](https://github.com/levkev/FluffyOS/issues/390) compared those 876 paths by SHA-256 against 53,985 regular files in the 55 indexed SDK archives and eight supplements. The supplemental command-chain archive supplied the sole byte match for `command-chain/hooks-configure-fonts` at `common/fonts`.

| Source files with identical bytes | Runtime paths |
| --- | ---: |
| One | 284 |
| Two, three or six | 27 |
| 383 (empty file) | 1 |
| None | 564 |

Uniqueness applies only within the scanned archives. Review the install rules before assigning provenance. In `scan.tsv`, count distinct runtime paths because each matching source gets a row. Use the part, commit and source path to inspect each candidate. The `notices/` directory includes candidates matched only by an empty file.

From `release-review/dev68-source-scan/`, keep the sibling dev67, dev68-sdk-notices and dev68-gnome-data directories in place. Verify the 78 files, rerun the archive scan and check the results again.

```sh
printf '%s  %s\n' 0dee7d79e023a99aebe536e981c6b28262b996bd586d76edb335da9eface40e4 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B scan.py &&
  sha256sum --strict --quiet -c review.sha256
```

### GTK language packs

[Issue #392](https://github.com/levkev/FluffyOS/issues/392) traced 185 of the 564 paths with no source archive match to Ubuntu language packs. SDK 187 downloads `language-pack-gnome-*-base` separately, keeps GTK 3 catalogs under `usr/share/locale-langpack/` and removes the Kabyle directory. This leaves 379 paths from that group to investigate.

The comparison checked all 87 base packages against the Ubuntu Noble snapshot dated 2026-06-12 19:00:13 UTC. It verified package hashes and control metadata. All 93 `gtk30.mo` and 92 `gtk30-properties.mo` files matched by path and SHA-256 across 86 packages. Only `language-pack-gnome-kab-base` had no runtime match. All 87 copyright files were identical. The source comparison below covers the matching catalogs. Distribution approval remains open.

From `release-review/dev68-gtk-packs/`, keep the sibling dev67 and dev68-sdk-notices directories in place. Use Python 3.14 with Zstandard support to verify the 93 evidence files and regenerate both tables offline. Look up the package in `catalogs.tsv`, then use `coverage.tsv` to locate the binary and notice by digest in `packages/` and `notices/`.

```sh
printf '%s  %s\n' 9db8cb166a39e2a65648b94eefd31f39130114ddc935bfe8c4b3ba677ee95ba7 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### GTK language pack sources

[Issue #394](https://github.com/levkev/FluffyOS/issues/394) checked 87 source descriptors and 87 native archives against the Noble updates source index from the same snapshot. Each descriptor matched the package name, version, archive size and SHA-256. This check used the index hashes without independently verifying individual uploader signatures.

In disposable Kubuntu, gettext 0.21 compiled all 185 matching PO inputs into byte-identical runtime catalogs. The test covered catalog compilation only. See `comparison.tsv` for source paths and both sides of the hash comparison.

From `release-review/dev68-gtk-sources/`, keep the dev68-gtk-packs folder and its dependencies above. Verify the 184 files and compare the archived VM hashes against the source inputs and ISO inventory offline. This command does not rerun the compiler.

```sh
printf '%s  %s\n' 0e2fa6dff29afaa63a64784b4b270d978a05841dad4bc8e5e1d2b9aa279ae86a review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### GTK emoji resources and Python scripts

[Issue #396](https://github.com/levkev/FluffyOS/issues/396) checked 54 of the 379 paths remaining after the language pack comparison. The initial estimate of 25 resources included the `gresource` executable. That executable remains among the 325 paths outside this check.

| Files | Comparison with the dev68 runtime |
| ---: | --- |
| 24 | In disposable Kubuntu, `glib-compile-resources` 2.88.0 reproduced the GTK 3.24.50 and 4.18.6 emoji bundles byte for byte using the upstream language data and XML templates. |
| 22 | Replacing only the first interpreter line of the Ubuntu package script with the observed runtime line reproduced the file hash. |
| 6 | The Vulkan registry scripts replaced the interactive Python interpreter line with the same two-line shell wrapper. Every byte after that wrapper matched the corresponding package script body. |
| 2 | Substituting GLib 2.84.4 and GObject Introspection 1.84.0 version values into their source templates reproduced both Python files. |

From `release-review/dev68-gtk-python/`, keep the sibling dev67, dev68-sdk-notices, dev68-gnome-data and dev68-source-scan folders in place. With Python 3.14 and Zstandard support, check the 16 evidence files, regenerate `scripts.tsv` and compare the resource inputs and saved compiler hashes. The script comparisons identify byte differences without establishing which build step introduced them.

```sh
printf '%s  %s\n' b08ba533c1fc6511b52250b0158b8b5de4b4604a2b4c92ab15d124f2ba034570 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### GNOME type libraries and Python bytecode

In disposable Kubuntu, the read-only SDK 187 supplied the tools and inputs to reproduce 85 of the 325 remaining files. The 240 still under review include the private GJS type library.

[Issue #398](https://github.com/levkev/FluffyOS/issues/398) compared 57 type libraries by path and SHA-256. All matched the SDK binaries. Only 56 had corresponding GIR introspection files in the SDK. Each of those 56 compiled to the dev68 bytes with at least one compiler.

| Exact compiler match | Files | Label in `comparison.tsv` |
| --- | ---: | --- |
| Only `g-ir-compiler` 1.84.0 | 46 | `old` |
| Only `gi-compile-repository` 2.84.4 | 7 | `new` |
| Both | 3 | `old+new` |
| No GIR for `GjsPrivate-1.0` | 1 | `none` |

The second compiler rejected six inputs involving Cogl. The first reproduced all six. This comparison starts from SDK introspection files and leaves their generation from upstream sources unverified.

[Issue #399](https://github.com/levkev/FluffyOS/issues/399) used SDK Python 3.12.3 to compile 28 PyGObject modules and one Pycairo module with absolute installation paths and the SDK source timestamps. All 29 sources matched the runtime inventory. All 29 cache files matched in full, including timestamp and size headers.

From `release-review/dev68-typelibs/`, keep the sibling dev67 and dev68-source-scan directories in place. With Python 3.11 or later, verify the 14 evidence files and regenerate `comparison.tsv` and `python.tsv` from the saved compiler outputs. This offline check does not execute the SDK tools.

```sh
printf '%s  %s\n' 8e356dbf89d54b6e9b55a9a68f3e50a9969e9d3f93259f17a70a4583ca474767 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  python3 -B pycheck.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Remaining GNOME paths on dev68

[Issue #401](https://github.com/levkev/FluffyOS/issues/401) rechecked the remaining 240 paths on the read-only ISO against their saved hashes. Of these, 229 matched SDK 187 at the same path, including all 190 ELF files. Those binary matches alone leave the corresponding source question open.

The following checks account for 17 files, including nine of the eleven paths absent from or different in the SDK. The two exceptions are `meta/snap.yaml` and `snap/manifest.yaml`.

| Files | Evidence |
| ---: | --- |
| 5 | Kubuntu regenerated the GLib schema cache and the Adwaita, hicolor and LoginIcons caches from runtime data. The SDK GdkPixbuf loader query reproduced the fifth cache after removing the mount prefix. |
| 9 | Replacing interpreter lines, wrappers or installation prefixes in Ubuntu packages reproduced seven scripts and two pkg-config files. See `packages.py` for each substitution. |
| 2 | The icon and Snap recipe matched runtime source archive `b31ceab2`. |
| 1 | Combining four desktop integration fragments at `aa504fd5` with the recipe parameters reproduced the launcher. The recipe does not pin that revision. |

In `review.tsv`, 223 rows remain open, including the 190 ELF files. Earlier digest-only leads still require provenance review. From `release-review/dev68-residual/`, keep the sibling dev67, dev68-sdk-notices, dev68-source-scan, dev68-gtk-packs, dev68-gtk-python and dev68-typelibs directories. With Python 3.14 and Zstandard support, verify the 28 evidence files and regenerate the table from saved results offline.

```sh
printf '%s  %s\n' b0458f04d41ee31a3f603d48c7e84507c4820b62a2a1dc97bab2b34f725329d5 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B check.py &&
  sha256sum --strict --quiet -c review.sha256
```

### GNOME templates and generated data

[Issue #403](https://github.com/levkev/FluffyOS/issues/403) checked the 33 non-ELF files still open in the preceding table. Of these, 25 matched the runtime SHA-256 after reconstruction.

- For 22 files, the comparison applied explicit version, path, interpreter and build settings to archived upstream inputs. HarfBuzz's own Meson initialization text reproduced its CMake configuration exactly. The generic CMake 4.2.3 helper produced extra comments and a trailing slash.
- In disposable Kubuntu, the libwacom database generator, libgweather location generator and GLib enum generator reproduced the tablet database, weather locations and weather enum XML. The offline check compares 821 input hashes against the retained archives and the three saved results against the runtime inventory.

Some settings were inferred from the installed files. The comparison does not establish historical build flags. The remaining 198 paths in this group comprise the 190 ELF binaries and eight rows marked `open` in `comparison.tsv`.

From `release-review/dev68-templates/`, keep the sibling dev67 and dev68-residual directories in place. With Python 3.14, verify the nine evidence files and regenerate the table offline.

```sh
printf '%s  %s\n' 9935b5bc9a0f8d0a498c18a84624eeed962a5efff2e60b1874ae03a7d672861c review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Perl hard links and GCC sanitizer libraries

[Issue #405](https://github.com/levkev/FluffyOS/issues/405) accounted for seven of the remaining 198 files. The Ubuntu archives record `perl5.38.2` as a hard link to `perl` and `perlthanks` as a hard link to `perlbug`. Extraction in disposable Kubuntu confirmed the shared inode in each package pair. Both target hashes matched dev68. This establishes the package relationship only.

The SDK recipe selects `strip --strip-unneeded` for ELF shared objects. GNU Binutils 2.46 reproduced the five installed ASan, HWASan, LSan, TSan and UBSan libraries from the staged Ubuntu packages. The `--strip-all` comparison produced identical bytes in all five cases, so the output alone cannot distinguish the flags.

From `release-review/dev68-perl-gcc/`, retain the sibling dev67, dev68-sdk-notices and dev68-residual directories. With Python 3.14 and Zstandard support, check the 12 evidence files and regenerate `comparison.tsv` from the archives and saved results.

```sh
printf '%s  %s\n' 62657714994d4a34d599e89bc95cba86334bc69bfbf0aea28eac861ea456f9c4 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### ELF source references

[Issue #406](https://github.com/levkev/FluffyOS/issues/406) checked all 184 remaining ELF files from SDK 187 against the dev68 hashes. Two copies of `gio-querymodules` share a build ID. All 26 allocated sections matched by name, type, flags, address, size and content. The copy under `usr/lib` includes `.debug_info`, while the one under `usr/bin` lacks it. Keep both paths and full hashes in the review.

The scan compared embedded C, C++, Rust and header paths with 63 retained archives. It removed recognized source directory prefixes and required a match including a directory name. For 111 files, one or more paths unique to a single archive pointed to the same candidate. Of those, 80 had at least two such paths. The other 73 had no unique path match. A reference can come from a dependency. All 184 ELF files and seven other paths remain open for source review.

From `release-review/dev68-elf/`, keep the sibling dev67, dev68-residual and dev68-perl-gcc directories. Verify the five files and regenerate `elf.tsv` and `references.tsv` offline. Use the latter to review the literal paths and ambiguous matches.

```sh
printf '%s  %s\n' d3549e9a276340f7c3bc7efc49cb565ea6c9d8c3e49fe17567a6accc2d946710 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Wayland protocol and documentation matches

[Issue #408](https://github.com/levkev/FluffyOS/issues/408) compared four of the seven remaining non-ELF files by SHA-256. The comparison records upstream candidates and does not identify a unique historical download.

| Runtime data | Result |
| --- | --- |
| Wayland XML and DTD | Both files matched releases 1.23.0 and 1.23.1. Only the DTD matched 1.24.0. Neither matched 1.22.0. |
| GNU C++ documentation tag | The copy in mm-common 1.0.7 and the saved GCC Doxygen download both matched. The GCC URL tracks the latest version, so use the saved digest. |
| libffi manual | The 3.5.2 release manual generated with Texinfo 7.2 differed. In disposable Kubuntu, `makeinfo` 7.1 reproduced the installed bytes from the release's `libffi.texi` and `version.texi`. The manual source also matched the retained SDK archive. |

The remaining group contains 184 ELF files, `GjsPrivate-1.0.typelib`, `meta/snap.yaml` and `snap/manifest.yaml`. Source and notice review remains open.

From `release-review/dev68-upstream-data/`, keep the sibling dev67, dev68-sdk-notices and dev68-templates directories. Verify the 24 evidence files and regenerate `comparison.tsv` and the six upstream notice copies offline. This checks the saved manual output without rerunning the formatter.

```sh
printf '%s  %s\n' 34b37d2b034cd84dc5df9363c7e155829d7ddabb427d805a8c0b53ac5282cb58 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B texinfo.py &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### GNOME Snap metadata

[Issue #410](https://github.com/levkev/FluffyOS/issues/410) compared `meta/snap.yaml`, `snap/manifest.yaml` and the embedded recipe from dev68 with the archived revision 164 copies. All three hashes matched. The recipe also matched the retained runtime source archive. The version string `0+git.b31ceab-sdk0+git.f0723a0` agrees with both source commit prefixes and the SDK 187 version string. The recipe names the SDK candidate channel, so this does not establish the exact SDK revision used by [build 3181790](https://launchpad.net/~desktop-snappers/+snap/gnome-46-2404/+build/3181790).

All six parts agreed after expanding build variables, checking empty defaults and comparing requested package names against the resolved lists. The manifest lists 354 distinct package and version pairs across the parts. Its 335 primed pairs matched the source index and notice inventory, including the binary and source descriptor hashes. The other 19 are marked `False` in `staging.tsv`. This flag describes manifest membership only.

This consistency check does not regenerate Snapcraft output. The two metadata files are tracked separately from the remaining 184 ELF files and `GjsPrivate-1.0.typelib`. Distribution review remains open.

From `release-review/dev68-snap-metadata/`, keep the sibling dev67, dev68-sdk-notices, dev68-gnome-notices and dev68-residual directories. Python 3.14 with Zstandard support checks the retained Ubuntu YAML parser package. Verify the 23 files and regenerate the package table offline.

```sh
printf '%s  %s\n' cad42356c02469125220b9beaafcba82ec74bc76cd994a55fe73d7f40497f8b5 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 GJS and gettext rebuilds

For #412, two scans of the four private GJS C and header files at
`46a4ae6d484af6161bc05c05e179290f7a847951` produced identical GIR and typelib
bytes. SDK 187 supplied the scanner, Python 3.12, GObject and Gio definitions,
prebuilt libgjs and mozjs, and g-ir-compiler 1.84.0. The Kubuntu guest supplied
GCC 15.2.0 and GIO 2.88.0. The verbose scan reported nine invalid closure
annotations in gjs-util.c and gjs-util.h. The resulting GjsPrivate-1.0.typelib
matches dev68 (`3e5f6b21660f336b0824d1b4770438c39806668b4d51e414992d41f4d0c16c55`).
This resolves the missing typelib comparison. The libgjs binary still needs review.

For #413, SDK GCC 13.3.0 compiled tools/bindtextdomain.c with the project flags
and a relocated SDK sysroot. The guest supplied the missing libgcc_s.so.1
(hash in bind.log). Only after SDK `strip --strip-unneeded` did the output match
both the SDK and dev68 bindtextdomain.so
(`2d36d885198c777885607c7d5d49be6c67135c97646793a807852d2ace4b3665`).
That leaves 183 of the 184 ELF files in this group for review under #79.

From `release-review/dev68-gjs/`, retain sibling dev67, dev68-elf and
dev68-typelibs. Verify the seven internal files and compare the saved outputs
against the source archives and runtime inventories offline. This checks
recorded evidence without rerunning the guest or rebuilding the full SDK.

```sh
printf '%s  %s\n' 27bc83f65413131c31d28254f605c55a25627e20f92f76ec62b547f1f2a5421b review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 GNOME desktop debug helpers

For #419, the disposable Kubuntu guest rebuilt all seven executables under
`usr/libexec/gnome-desktop-debug/`. These cover idle monitoring, languages,
PNP IDs, wall clock, XKB information, desktop thumbnails and display debugging.
SDK 187 GCC compiled GNOME Desktop `33516379260c09db7435432c7a250ce64afaad6e`
with gdesktop-enums.h from desktop schemas `cdc2142b245fd22c1e8f728e9bc5323e7ed42560`.
The initial guest library set introduced an extra exported symbol. Using
Core24 revision 1643 for the six supplemental libraries resolved it.

The raw files differ from dev68. For each pair, the verifier checks the
runtime hash against #406, ignores the 20-byte GNU build ID payload and
removes the build-tree RUNPATH from the rebuilt dynamic table in memory.
It rejects an active RPATH or RUNPATH in the runtime. All other bytes match.
Changing one machine-code byte in each rebuild failed all seven comparisons
as expected. This checks source correspondence only. It does not test helper
behavior or reproduce the full SDK build.

From `release-review/dev68-gnome-debug/`, keep sibling dev67 and dev68-elf.
Check the six files and repeat the comparisons offline.

```sh
printf '%s  %s\n' f66015bb46d7a53ec7ab9d1a00271aef758bcdb043d9a3ae1be07fd9404acd4c review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 ELF source strings

For #415, compare the 183 remaining ELF files with the 63 SDK archives from
#406. The scan finds distinct NUL-delimited printable ASCII strings of 10–240
bytes in `.rodata` and searches for exact double-quoted matches in C, C++,
header and Rust files. Only strings found in one archive count. The 23,307
file/string pairs in `matches.tsv` include a sample source path for each match.

| Earlier source path evidence | One archive, at least two strings | One archive, one string | Multiple archives | No match |
| --- | ---: | ---: | ---: | ---: |
| Candidate present | 52 | 4 | 53 | 2 |
| No candidate | 36 | 9 | 20 | 7 |

All 56 single-archive results with earlier candidates agree with the path
scan. Start rebuild planning with the 36 new multi-string results. Treat
single strings with caution. For example, both gtk-launch executables matched
only `/usr/share/locale` in a Meson test. Even multiple strings can come from
dependencies or examples. The scan does not parse source syntax or expand
macros. All 183 binaries still need review under #79.

From `release-review/dev68-literals/`, keep sibling dev67 and dev68-elf.
Verify the script and both tables, regenerate them offline and check again.

```sh
printf '%s  %s\n' a9ec14f9244082155cd45a697998ebc0868eff22c32f0fc8301ec38f69a7d1f1 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 GTK 3 input modules

For #417, all 13 input modules under GTK 3.0/3.0.0/immodules match the
retained runtime after two metadata adjustments in memory. The raw files
differ. The verifier checks each runtime SHA-256 against the #406 inventory,
then compares the entire file after these adjustments.

- Ignore only the 20-byte GNU build ID payload in each file.
- In the rebuild, remove the build-tree RUNPATH entry from the dynamic
  table, preserving the unused string offset after the terminator. Require
  the expected search string and reject any active runtime RPATH or RUNPATH.

All other bytes, including machine code and read-only data, match. Flipping
one code byte per module broke all 13 comparisons. Together with the seven GNOME helpers in #420, these
13 normalized matches leave 163 ELF files awaiting comparison. Exact build
IDs and the full SDK build remain unverified.

The disposable Kubuntu guest compiled GTK 3.24.50 sources from
`93f05958bd683cb573236bd2a4cede68160595ca` with SDK 187 GCC 13.3,
SDK headers, libraries and Wayland scanner, plus guest libgcc_s.so.1.
The standalone script reconstructs config.h and uses GTK's structured
logging, source path spelling and aliasing flags. It suppresses deprecation
warnings. The retained stripped outputs are internal evidence only.

From `release-review/dev68-gtk-im/`, keep sibling dev67 and dev68-elf.
Check the four files and repeat the offline comparison without a guest.

```sh
printf '%s  %s\n' 4416ebbfc9881d9c35f42066f48c9676ca3f3d7cd4c9f2e765d3c77b60ceeaec review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 libinput comparisons

For #421, a disposable Kubuntu guest rebuilt all 15 libinput files in
the #406 inventory from 1.29.1 commit `dc2c1ad181be88e1487468f7ca6f9d320981f133`.
SDK 187 supplied GCC, Meson and the final C library. The build used Core24
revision 1643 support libraries, guest dependency metadata and guest mtdev
headers and library. The guest lacked GTK pkg-config metadata, so the GUI
was compiled separately with SDK GTK 4 and the retained Wayland protocol.
The build used the release tag for the generated version header and restored
the original build paths. GCC warned about two ignored read results in
libinput-record.c. No input tools were executed or device events collected.

The two fuzz helpers differ only in GNU build IDs. The remaining 13 files,
including libinput.so.10.13.0, also differ in the dynamic table. The offline
check ignores the 20-byte build ID payload and removes the expected build
RUNPATH in memory, preserving its offset after the terminator. It rejects
active runtime RPATH or RUNPATH entries. Every other byte matches. A one-byte
code change failed comparison in each file. These are normalized comparisons,
leaving 148 ELF files to compare under #79. Runtime behavior remains untested
by this check.

From `release-review/dev68-libinput/`, retain sibling dev67 and dev68-elf.
Verify the eight files and compare saved builds against the runtime offline.

```sh
printf '%s  %s\n' c9717ee58b3731a5d077a88541e48fbfe9c5ffbbea614bf93e9158bcabe3e237 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 GdkPixbuf and WebP comparisons

For #423, the disposable Kubuntu guest rebuilt the GdkPixbuf 2.42.12 library,
GIF and TIFF loaders, csource, pixdata, thumbnailer and query-loaders from
`e4315fb8553776e13d39e3f2e0ea8792db61720c`. For #424 it also rebuilt the
WebP loader from `52232e4ba282b2fed68e8fcb4b5d45ed0eaa4ed3`. SDK 187 GCC
compiled the C sources. The guest supplied GLib code generators and Ninja.
Local pkg-config files linked SDK JPEG and TIFF libraries. Introspection was
disabled for this binary comparison. No images were loaded.

All eight raw files differ from dev68. The verifier checks runtime hashes
against #406, ignores only the 20-byte GNU build ID payload and removes the
expected build RUNPATH entry in memory, retaining its offset after the
terminator. It rejects active runtime RPATH or RUNPATH entries. All other
bytes match. Each of eight single-byte code mutations failed comparison.
This leaves 140 ELF files to compare under #79, including the SVG loader.

From `release-review/dev68-pixbuf/`, keep sibling dev67 and dev68-elf.
Verify the six internal files and compare the saved builds offline.

```sh
printf '%s  %s\n' 473f2f70f32979bb00517bb615ff64901c5c633beab4e1a751d5f1772f6ebb44 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 ELF reconciliation through PR #425

For #426, `ledger.tsv` records one row per runtime path in the #406 inventory.
Each row contains the runtime SHA-256 and comparison status. Rebuilt rows also
identify the evidence folder, archive member and raw rebuild SHA-256.

| Comparison | Paths |
| --- | ---: |
| Byte-identical | 1 |
| Only the GNU build ID differs | 2 |
| Build ID and build-time RUNPATH differ | 41 |
| Awaiting comparison at this checkpoint | 140 |
| Total | 184 |

The verifier checks all 184 runtime hashes and rejects duplicate or ambiguous
rebuild assignments. It compares all bytes after the metadata adjustments
described above and rejects a one-byte code mutation for each of the 44
rebuilds. This snapshot checks binary correspondence across batches. It does
not establish distribution clearance or replace the individual source checks.

From `release-review/dev68-elf-ledger/`, retain sibling dev68-elf, dev68-gjs,
dev68-gtk-im, dev68-gnome-debug, dev68-libinput and dev68-pixbuf. Verify the
two files, regenerate the ledger offline and check its digest again.

```sh
printf '%s  %s\n' 71db1b61f30984e17949516fb74412c68a008ce86b6a49deb47ca05883e5b85f review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 SVG loader

For #424, the disposable Kubuntu guest built `libpixbufloader_svg.so` offline
from librsvg 2.61.1 commit `7a19a9216b4d81ba48c834351ab1e75793ae80f7`.
The verifier checks Rust 1.96.0, Cargo and the standard library against the
retained channel manifest and 348 registry archives against Cargo.lock.
Each full build logged 42 registry packages plus the local loader. The
loader linked against SDK 187 libraries, including prebuilt librsvg.

The release profile produced different machine code. The upstream Meson
wrapper selects Cargo's development profile when debug is enabled. Cargo
reported an unoptimized build with debug information. Using that profile,
the SDK GCC 13.3 driver, LLD 22.1.2 and the runtime library order reproduced
all 240,275 code bytes. Recompiling the loader with cached dependencies
produced the same stripped file twice.

Only the 20-byte GNU build ID differs from the 479,728-byte dev68 file.
The comparison rejects the release build and a one-byte code mutation.
No images were loaded. This adds one normalized comparison to the #426
checkpoint and leaves 139 ELF files to compare, including librsvg itself.

From `release-review/dev68-svg/`, keep sibling dev67, dev67-sdk-tools,
dev67-librsvg, dev67-cargo-c and dev68-elf. Verify the 23 internal files
and compare the retained outputs offline.

```sh
printf '%s  %s\n' a4145b56b27e49a1e82bff486e30443411fd3a0e980f36e89ec8b46b1e9ba014 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 GLib command-line tools

For #429, SDK 187 GCC rebuilt 12 tools covering 13 runtime paths in the
disposable Kubuntu guest. GLib 2.84.4 commit
`41eca60845d3fc309af361f5e7f801ba339099aa` lacked the GVDB submodule
contents. The companion retains [GVDB revision 2b42fc7](https://gitlab.gnome.org/GNOME/gvdb/-/commit/2b42fc75f09dbe1cd1057580b5782b08f2dcb400)
from the upstream wrap file. Meson configured without generating introspection
data or tests. The final build used the SDK's glibconfig.h, sized-free
settings, libelf and prebuilt shared libraries. GCC reported two potential
null pointer dereferences while compiling GIR parser and writer code.

The verifier checks the original runtime hashes first. For the unstripped
gio-querymodules and glib-compile-schemas under the GLib library directory,
it checks that stripping copies preserved all allocated sections. Debug data
is outside the comparison. The second gio-querymodules path in /usr/bin
is already stripped.

Only the GNU build ID differs for gio-launch-desktop. For the other 12
paths the check also removes the expected build RUNPATH in memory. All
remaining bytes match. Changing one code byte failed each comparison.
These results leave 126 ELF paths to compare under #79.

From `release-review/dev68-glib-tools/`, keep sibling dev67 and dev68-elf.
Verify seven files and repeat the offline checks.

```sh
printf '%s  %s\n' e80eb4673ebc213c4de0d1bd12b47eca3134cde55f99d9f6f93938c4398a1904 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 GLib shared libraries

For #431, the disposable Kubuntu guest reused the GLib 2.84.4 and GVDB
inputs above with SDK 187 GCC. The first link against the SDK Sysprof
archive differed from the runtime. The guest also detected a libmount
function absent from the SDK, which stopped the initial Ninja build.

The final link reused compiled objects and built the capture archive from
[Sysprof 02e50ef](https://gitlab.gnome.org/GNOME/sysprof/-/commit/02e50efa49885a5a20a84a8cd7feda10ae7e7e98)
as pinned by GLib, with libunwind disabled. It rebuilt tracing code and
compiled gunixmounts.c with HAVE_MNT_MONITOR_VEIL_KERNEL unset.
The companion retains the initial log including compiler warnings.

After stripping rebuilt copies, only the GNU build ID differs for GLib.
GIO, GIRepository, GModule, GObject and GThread also require removal of
the expected build RUNPATH in memory. All other bytes match the six
hash-checked runtime files. Flipping one byte in each text section failed
all six comparisons as expected. This leaves 120 ELF paths under #79.

From `release-review/dev68-glib-libs/`, keep sibling dev67, dev68-elf
and dev68-glib-tools. Verify the seven companion inputs and rerun offline.

```sh
printf '%s  %s\n' 412b81ce3d9d32aa914775d9d81952c079ed04b116dcafd9d440c3ef1102438b review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 Pango libraries and utilities

For #433, SDK 187 GCC rebuilt Pango 1.56.4 from commit
`5f589a7e0e61dca3f976da172cf55743ace77a38` in the disposable Kubuntu
guest. Local pkg-config copies pointed at the mounted SDK. Meson used
optimization level 3 with debug information, without introspection,
examples or upstream tests. GCC emitted an array bounds warning in
pango-language.c.

The runtime string tables retain the SDK staging directory
`/build/gnome-46-2404-sdk/stage/usr/lib/x86_64-linux-gnu` even though
the runtime has no active RPATH or RUNPATH. Relinking with that directory
reproduced the string tables. After stripping rebuilt copies, the verifier
checks the runtime hashes and compares all bytes after normalizing the GNU
build ID and removing the expected build RUNPATH tag in memory.

Pango, PangoFT2, PangoCairo, PangoXft, pango-list, pango-segmentation and
pango-view matched. Changing one code byte per file failed each comparison.
This leaves 113 ELF paths under #79.

From `release-review/dev68-pango/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' e239d1c6886ce63477cab73268194de6dd51815c61c9d9d3f20470b2c94f4993 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 GNOME Desktop shared libraries

For #435, SDK 187 GCC rebuilt libgnome-desktop-3, libgnome-desktop-4,
libgnome-bg-4 and libgnome-rr-4 from GNOME Desktop commit
`33516379260c09db7435432c7a250ce64afaad6e` in the disposable Kubuntu guest.
The build used SDK pkg-config copies with the iso-codes prefix set to
`/usr` and guest metadata for the XKB data directory. With introspection
disabled, Meson interpreted empty strings as missing source files. The
build script substitutes empty lists in the three affected Meson files
in the extracted tree. The archived source remains unchanged.

Relinking with the same SDK staging directory as Pango reproduced the
retained strings. After stripping rebuilt copies, all four matched the
hash-checked runtime files except for GNU build IDs and the expected
build RUNPATH tags. The verifier confirms the runtime has no active
RPATH or RUNPATH and rejects a one-byte code change in each rebuild.
This leaves 109 ELF paths under #79.

From `release-review/dev68-gnome-libs/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 1168658e84f35ba010c40341725a4bf399c87fe41f7db70f13a8910af526d1d7 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 JSON-GLib

For #437, SDK 187 GCC rebuilt libjson-glib-1.0, json-glib-validate and
json-glib-format from commit `8273a7d2539c115c0eb1bcc9e8cd9d26fcde204a`
in the disposable Kubuntu guest. The build used relocated pkg-config
metadata and the SDK staging path described for Pango. All three stripped
copies matched the hash-checked runtime files after normalizing GNU build
IDs and removing the expected build RUNPATH tags in memory. The verifier
rejects active runtime search paths and detected one changed code byte
per rebuild. This leaves 106 ELF paths under #79.

With the rebuilt library on the guest library path, the validator accepted
a JSON object and rejected a missing value. The formatter preserved both
the palette string and the integer revision. The offline check inspects
the recorded output and samples. It does not run the guest programs or
the upstream test suite.

From `release-review/dev68-json-glib/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' b3e728b125b1ba8fdb02a57b13614592e52227bd82ee26c3d374bc86d47a6d62 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 AT-SPI and ATK

For #439, SDK 187 GCC rebuilt ATK, AT-SPI, the bridge, its GTK 2 module,
the bus launcher and the registry daemon from at-spi2-core commit
`46c8de80022d28eef2da58f1054b5bff745ed7e0` in the disposable Kubuntu
guest. Meson detected the guest's dbus-broker-launch. The final launcher
compile omitted the DBUS_BROKER definition and retained dbus-daemon.
GCC warned about an unchecked write return value in the launcher.

Relinking with the SDK staging directory described for Pango reproduced
the embedded paths. All six stripped rebuilds matched the hash-checked
runtime files after normalizing GNU build IDs and removing the expected
build RUNPATH tags in memory. Each one-byte code mutation failed comparison.
This leaves 100 ELF paths under #79.

Five upstream ATK test programs loaded the rebuilt library and passed
seven cases covering documents, roles, relations, states and values.
The offline check verifies the recorded results. Desktop screen-reader
interaction and the running accessibility bus were outside these tests.

From `release-review/dev68-atspi/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' ae85d964c9a70bd3fd31f9692beb5d70c883abed26bcb74579143d73d4128951 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 Cairo and Pixman

For #441 and #442, SDK 187 GCC rebuilt Cairo
`4541e0cd3a751b85e52e2a83d02ac6145a5efa85` and Pixman
`9cc163c9da0fb4da430641715313d95a6ec466d9` in the disposable Kubuntu
guest. Cairo's generated feature header matched the SDK copy. The build
log retains compiler warnings including a repeated _FORTIFY_SOURCE
definition and possible uninitialized values.

Cairo, GObject, the script interpreter, FDR and trace used the same staging
path as Pango. After stripping copies and accounting for the GNU build ID
and expected build RUNPATH, all five matched the runtime. Pixman's first
link resolved sqrtf against the guest's GLIBC_2.43. Linking directly with
the SDK's libm.so.6 left only a GNU build ID difference. The checks verify
the runtime hashes and reject a changed code byte in each of the six files.
This leaves 94 ELF paths under #79.

A guest program drew a green square on a transparent 4 by 4 ARGB32 surface.
It checked four opaque green pixels and twelve transparent pixels with
rebuilt Cairo, then again with both rebuilt libraries loaded. The offline
checks inspect the recorded results. Neither upstream test suite ran.

From `release-review/`, keep dev67 and dev68-elf alongside these two
directories. Verify each five-file manifest and repeat both comparisons.

```sh
(
  set -e
  for pair in \
    dev68-cairo:7c7a32004166d8ee1d61de68ff0d597222ca814b102b76b60df0ab256352294e \
    dev68-pixman:baa241d09c7ce58b77f7ff3d8315669426209a3a3310f30dc4ca4ebf2f353cb0
  do
    (
      cd "${pair%:*}"
      printf '%s  review.sha256\n' "${pair#*:}" | sha256sum --strict -c -
      sha256sum --strict --quiet -c review.sha256
      python3 -B verify.py
      sha256sum --strict --quiet -c review.sha256
    )
  done
)
```

### Dev68 Pycairo

For #444, SDK 187 GCC rebuilt the Python 3.12 extension from Pycairo
commit `17799d42b73923bfa94f1492bc191f761ec8fbb7`. The first build
embedded guest SDK paths in Python header assertions. Using GCC's
`-fmacro-prefix-map` restored the original /usr/include/python3.12 paths.
The final link reproduced the SDK staging path described for Pango.

After stripping the rebuilt copy, only the GNU build ID and expected
build RUNPATH differed from the hash-checked runtime extension. The
verifier rejected a changed code byte. This leaves 93 ELF paths under #79.

In the disposable guest, Python 3.12 checked the imported extension path
and confirmed that the process loaded both rebuilt libraries from #443.
The Python drawing test verified the same 16 pixels as the C test.
The offline command checks the recorded result without running Python
3.12 or loading the guest extension.

From `release-review/dev68-pycairo/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' cee2953309c987fb87f36762d7b57016062aac0866f3f4ea29c305934055ff89 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 PyGObject

For #446, SDK 187 GCC rebuilt the Python 3.12 extensions `_gi` and
`_gi_cairo` from PyGObject commit `a6422092fba7e48639f84491b9e718abdf8f57ba`.
The companion includes the [pythoncapi-compat revision](https://github.com/python/pythoncapi-compat/commit/632d1aa0c4be6c67498d6b97630ddd7d7eb0f90a)
pinned in the upstream wrap file. The build applied PyGObject's Meson
patch to the extracted dependency and used the Python header path mapping
described above. Relinking omitted the temporary libffi search path and
retained the expected SDK staging path.

Both stripped copies matched the hash-checked runtime files after accounting
for the GNU build IDs and build RUNPATH tags. The verifier rejected a changed
code byte in each copy. This leaves 91 ELF paths under #79.

The disposable VM imported both rebuilt extensions and the Pycairo rebuild.
Python round-tripped a GLib string variant, stored a Cairo context in a
GObject value and retrieved it to draw the square. All 16 pixels matched
with the rebuilt Cairo and Pixman libraries loaded. The offline command
checks the recorded test result and repeats the file comparisons.

From `release-review/dev68-pygobject/`, keep sibling dev67 and dev68-elf.
Verify the six companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 4d89424fd09b28066031a51e6b97d62fc432e2423a2d046d76c3d2178401b76f review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 GObject Introspection

For #448, SDK 187 GCC rebuilt the Python 3.12 scanner extension and
libgirepository-1.0 from GObject Introspection 1.84.0 commit
`b45f51b000a5de089205d4552638f5fe66a71357`. Meson also needed test sources
from `82e531aa925683e30bf82790d47af181c4bb6876`. Both archives came from
the retained SDK source set.

The guest used extracted Ubuntu packages for Bison 3.8.2 and Flex 2.6.4
after checking their hashes against the guest APT metadata. Bison reported
seven shift/reduce conflicts. The final link omitted the guest SDK's
temporary libffi search path and reproduced the original staging path.

Both stripped copies matched the hash-checked runtime files after accounting
for GNU build IDs and build RUNPATH tags. One changed code byte in each
copy failed comparison. This leaves 89 ELF paths under #79.

Python imported the rebuilt scanner and constructed a SourceScanner.
The rebuilt library reported version 1.84.0. The offline command checks
the recorded result and repeats the comparisons. The upstream test suite
and generation of introspection data were outside this check.

From `release-review/dev68-gi/`, keep sibling dev67 and dev68-elf.
Verify the seven companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' e48e03987d5fbf571ad1d701a25b09800832e4ef01391e5af24a4d9453000bf8 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 libpeas

For #450, SDK 187 GCC rebuilt libpeas 1.36.0 from commit
`7f245fa5158204621c3469756a951b68a651c4fe`. The Python loader initially
differed by three code bytes with the SDK's PyGObject 3.54.2. Recompiling
with the retained Ubuntu PyGObject 3.48.2 header and corresponding version
definitions resolved those differences. This identifies a matching build
configuration. It does not establish the original build environment.
GCC warned about deprecated PyEval_InitThreads and an unused local variable.

After stripping copies and accounting for GNU build IDs and expected build
RUNPATH tags, the core and GTK libraries, Python loader and two demo plugins
matched their hash-checked runtime files. The verifier rejected a changed
code byte per file. This leaves 84 ELF paths under #79.

In the disposable guest, the rebuilt engine loaded helloworld automatically
when asked to load secondtime. Unloading helloworld unloaded both plugins.
The offline check verifies the recorded result. The test did not open a GTK
window or run a Python plugin.

From `release-review/dev68-peas/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' df876b14f1972a2ab126f6f868ca5930881bd8d15b5e82367199633e40e40dd8 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 libportal

For #452, SDK 187 GCC rebuilt libportal and its GTK 3 and GTK 4 libraries
from commit `8f5dc8d192f6e31dafe69e35219e3b707bde71ce`. GCC reported a
deprecated gdk_x11_surface_get_xid call in the GTK 4 implementation.
The link reproduced the staging path described for Pango. After stripping
copies and accounting for GNU build IDs and expected build RUNPATH tags,
all three matched the hash-checked runtime files. The verifier rejected
one changed code byte per copy. This leaves 81 ELF paths under #79.

Each GTK library loaded in a separate process on a private D-Bus session
in the disposable VM. Both processes confirmed the rebuilt library paths,
resolved xdp_parent_new_gtk and created and released a portal object.
The offline check verifies the recorded results. These checks did not
open a GTK window or request a desktop portal operation.

From `release-review/dev68-portal/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' a263734c8f47fd121faec77d55a1e17e9a66e4a55aa9a98736bf8564d00d0f77 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 ELF reconciliation through PR #453

For #455, `through453.tsv` records all 184 paths from #406, including the
runtime hash, comparison state, companion folder, archive member and
rebuilt hash where available. It retains the 44 results through #425 and
adds 59 distinct paths from the SVG loader through libportal.

| Comparison | Paths |
| --- | ---: |
| Identical bytes | 1 |
| GNU build ID differs | 6 |
| GNU build ID and build RUNPATH differ | 94 |
| Same two differences after stripping debug information from reference copies | 2 |
| Pending | 81 |

The two stripped references are the GLib tools described above. The 103
matches cover file comparisons only. They do not establish functional
coverage, distribution clearance or full image reproducibility.

From `release-review/dev68-ledger453/`, retain the sibling directories
used by the earlier ledger and all comparisons from SVG through libportal.
The command checks 15 pinned manifests and their listed files before and
after replay. It regenerates the earlier ledger in this directory, reruns
the 14 subsequent verifiers in separate processes, rejects repeated paths
and checks the complete table against the retained bytes.

```sh
printf '%s  %s\n' 101aac29fb7af7de04c64a55c3d30ff7b22508abb511d491ff8c43ca88c7b25e review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 FriBidi

For #459, SDK 187 GCC rebuilt FriBidi from
`68162babff4f39c4e2dc164a5e825af93bda9983`. The companion retains
compiler warnings from table generation, a fortified copy operation and
test input handling. After stripping rebuilt copies, the library differed
only in its GNU build ID. The command-line tool also had the expected
build RUNPATH. Both comparisons checked runtime hashes and rejected a
changed code byte. This leaves 79 ELF paths under #79.

All eight upstream tests passed in the disposable guest, including
BidiTest and BidiCharacterTest. A separate command-line check preserved
the Latin prefix and reversed the visual order of three Hebrew letters.
The offline verifier checks the recorded results and repeats the file
comparisons. This does not establish desktop layout or font coverage.

From `release-review/dev68-fribidi/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' bb48ccf034f623529ea7e3bd9de557668078ec5484c0a9020557c8bbd70a9a03 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 HarfBuzz

For #454, SDK 187 G++ rebuilt five HarfBuzz libraries and four tools from
`22f77d48abc35c1e053d02f1ada0d8f1ce1b8423`. The FreeType adapter needed
the staged headers in the system include search path. Linking hb-info
against the shared GObject library required omitting two duplicate
GObject objects. The final links used SDK libm and the SDK stage path.
After stripping rebuilt copies, only GNU build IDs and build RUNPATH
entries differed. The verifier checks runtime hashes and rejects a
changed code byte in each pair. This leaves 70 ELF paths under #79.

In the disposable guest, hb-info queried DejaVu Sans. Subsetting with
retained glyph IDs preserved glyphs and positions for FluffyOS and
Arabic text. hb-view rendered a PNG. Offline replay checks the recorded
result and PNG signature and repeats the binary comparisons. Upstream
tests and desktop rendering were outside this check.

From `release-review/dev68-hb/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 1a9081b499940438963d15d2fcf120d3c83a412e27ef10c72a0fc0b2fa4afaf4 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 gtkmm

For #505, SDK 187 GCC rebuilt gtkmm 4.18.0 from
`d4ab096c8990ab3fa9673a62233fa85ae96b3a58` with Meson maintainer
mode, C++17 and `-O3`. Six objects initially embedded the SDK staging
prefix in C++ assertion paths. Recompiling them with the more specific
header mapping last restored the original `/usr/include/c++` paths.

After linking with both SDK stage library directories and stripping,
the 6,506,080-byte library matched the retained file except for the
GNU build ID and the build RUNPATH entry. The retained file has no
active RPATH or RUNPATH. Replay checks the source archive, compares
all bytes after normalizing those two differences and rejects a
one-byte change in executable code.

In a disposable Kubuntu Wayland session, the same C++ probe ran
against the SDK binding and the rebuild with GTK criticals fatal.
Both mapped a checkbox and emitted exactly one signal per toggle
on and off. The probe cleared focus before detaching the child.
This checks widget behavior only, without qualifying an entire snap.

From `release-review/dev68-gtkmm/`, keep sibling dev67 and dev68-elf.
Verify the nine companion files and repeat the offline comparison.

```sh
printf '%s  %s\n' 5c3af268b6016f8da622c8ba19b9ec5849787d27ede2d7261eed418f05e3050e review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 libffi

For #507, SDK 187 GCC rebuilt libffi 3.5.2 from
`e2eda0cf72a0598b44278cc91860ea402273fa29`. The default Autotools
build selected `-O3`. Setting `CFLAGS=-O0` at configure time with
`--prefix=/usr/lib --disable-docs` produced an exact match after
`strip --strip-unneeded`. All 80,800 bytes of
`usr/lib/lib/libffi.so.8.2.0` match the retained runtime, including
the GNU build ID. Replay also rejects a one-byte change in code.

A C probe loaded the rebuilt library in the disposable x86-64 guest.
It used the default ABI to pass a 64-bit integer greater than 2^32,
a double and a negative 32-bit adjustment. It verified the size and
both fields of the returned structure (4294967292 and -2.5).
This covers a fixed signature on one architecture.

From `release-review/dev68-libffi/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparison.

```sh
printf '%s  %s\n' 1b2867032c933856c07f6902983eecdc6f51876f79a0744e532cf23feca0078e review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 fc-cache

For #509, SDK 187 GCC compiled the Fontconfig 2.15.0 utility from
`72b9a48f57de6204d99ce1c217b5609ee92ece9b` at `-O0` with gettext
and the SDK library. The SDK recipe at
`f0723a01b0e0bbd823e67da70654d1c50f45edae` applies
`fontconfig-delay.patch`, which removes the two-second wait after
cache changes. The rebuild applied that patch with zero fuzz.

The stripped executable differs in its GNU build ID and the order
of 32 imported Fontconfig names in `.dynstr` with corresponding
`.dynsym` offsets. Replay sorts only those names, remaps each offset
to preserve its original symbol and compares every other byte except
the build ID. It rejects both a code mutation and a swap of two
symbol references. This is a normalized match.

In a private guest font directory the rebuilt utility cached one
DejaVu Sans font. A second run reused the cache with an unchanged
checksum. After moving the font out and forcing a refresh, the cache
reported zero fonts and the SDK fc-list returned an empty list.

From `release-review/dev68-fc-cache/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparison.

```sh
printf '%s  %s\n' c42787dd6f61b7aa7e650e1547cf2b491263fc5364dacd2f3d751cb8f7c36b2d review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 libhandy

For #511, SDK 187 GCC rebuilt libhandy 1.8.3 from
`9b0071408ce86a3ef843806fddd723a85f6f2416` with Meson at `-O3`.
The initial link changed dependency and symbol ordering. Relinking
the same objects with the retained dependency order and explicit
SDK libm.so.6 and libc.so.6 produced a 728,096-byte stripped library.
Replay compares every byte after normalizing the GNU build ID and
the checked SDK stage RUNPATH. The retained file has no active
RUNPATH or RPATH. A one-byte code mutation fails comparison.

In the disposable Wayland guest, 29 of 30 upstream test programs
passed with the user's GTK settings. Both the SDK and rebuilt
libraries aborted test-style-manager with exit 134 under fatal
warnings. HdyStyleManager reports that using it together with
`gtk-application-prefer-dark-theme=true` is unsupported.

With an empty private XDG_CONFIG_HOME both style probes passed.
All 30 programs (147 cases) passed against the final rebuild and
rebuilt GTK 3 with that isolated configuration and fatal warnings
enabled. Issue #512 tracks the original settings conflict.

From `release-review/dev68-libhandy/`, keep sibling dev67 and dev68-elf.
Verify the seven companion files and repeat the offline comparison.

```sh
printf '%s  %s\n' 74d54b0263314b5e2f0b4b36d763345871876440978610a543bb880a79642bfc review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 GtkSourceView

For #514, SDK 187 GCC rebuilt GtkSourceView 5.16.0 from
`26ddc992023cff45f7f9dad8d69b058ea9ebd891` with Meson at `-O3`.
The stripped library matches the retained runtime after normalizing
the GNU build ID and checked SDK stage RUNPATH. Replay rejects a
one-byte change in executable code.

A Wayland probe loaded the rebuilt shared library and rebuilt GTK 4,
mapped an editor, replaced two matches and restored the original text
with one undo. The guest used the SDK XML and ICU libraries locally.

The 26 upstream test programs link the static core. After compiling
the test objects with Ninja, the test links needed explicit dependency
search paths for Cairo's LZO dependency. All programs exited successfully
on the first run, but 115 of 387 cases skipped. The syntax test looked
for language definitions under the test directory and skipped all 97
fixtures. Rerunning each with private links to the archived language
and style data gave 93 passes, one MediaWiki skip and three failures.

Counting each case once gives **365 passed, 19 skipped, 3 failed**.
The other 18 skips are marked known failures upstream. Both SDK and
rebuilt shared libraries reproduced the CIR, GDB and shell failures
and the MediaWiki skip using the public highlighting API. The C control
passed on both. See #515. Replay verifies these recorded outcomes,
including the failures. It does not rerun the guest tests.

From `release-review/dev68-gtksourceview/`, keep sibling dev67 and dev68-elf.
Verify the ten companion files and repeat the offline comparison.

```sh
printf '%s  %s\n' 90934ded3890206c420b868079965f9e81674f8f268cd06113ac6d8aaa650532 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 libsoup

For #517, SDK 187 GCC rebuilt libsoup 3.6.5 from
`766e17528251c9b696a6076300ac61adc95536ac` with Meson at `-O3`.
Linking the SDK system Sysprof archive first produced a smaller
library. The retained binary contains paths into the bundled
Sysprof subproject. The rebuild used the
[Sysprof revision pinned by libsoup](https://gitlab.gnome.org/GNOME/sysprof/-/commit/8f8ce85327f1be9e099c569b2c9b94515f9518b7)
and restored the SDK stage and MIT Kerberos build search paths.

The stripped 735,792-byte library matches after normalizing the GNU
build ID and checked build RUNPATH. The retained runtime has no
active RPATH or RUNPATH. Replay checks the archive against the wrap
revision and pinned digest and rejects a one-byte code mutation.

In the disposable guest, a C probe loaded the SDK and rebuilt libraries
separately. Both round-tripped UTF-8 form data, reserved characters
and an empty value. A multipart round trip preserved the text, filename,
media type and eight binary bytes including embedded zeros. These
offline checks do not qualify network connections or TLS.

From `release-review/dev68-libsoup/`, keep sibling dev67 and dev68-elf.
Verify the eight companion files and repeat the offline comparison.

```sh
printf '%s  %s\n' a22a22339fd2fdbef6468c792044171f73e83966c12e6e7ceaf784076735d32e review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 libadwaita

For #519, SDK 187 GCC rebuilt libadwaita 1.7.7 from
`a1d61c37edee830ddc88b5011e35bf6230f2d454` at `-O3`.
All six stylesheet and accent patches came from the archived SDK
recipe in its listed order. Two hunks rejected with zero fuzz and
applied with fuzz 1 on fresh source using the recipe's patch defaults.

Relinking the objects with direct SDK dependencies including libm.so.6
and libc.so.6 restored the symbol order. The 2,755,872-byte stripped
library matches after normalizing the GNU build ID and checked stage
RUNPATH. The retained library has no active RPATH or RUNPATH.
Replay checks source and patch hashes and rejects a one-byte code change.

In the disposable Wayland guest, 62 upstream programs linked the static
internal library. All 379 cases passed without skips. Replay checks each
program's numbered results against its test plan. A separate probe loaded
the SDK and rebuilt shared libraries in turn with rebuilt GTK 4. Both
resolved the patched brown accent to `#b39169`, mapped a switch row in
a list box and emitted two state notifications when toggled on and off.
This checks the bundled library without changing FluffyOS palettes.

From `release-review/dev68-libadwaita/`, keep sibling dev67 and dev68-elf.
Verify the seven companion files and repeat the offline comparison.

```sh
printf '%s  %s\n' 295986729c315c4087b2a26162dfb443f46c546b4442b35c1432181b9349206c review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 SVG rendering checkpoint

For #523 the disposable Kubuntu guest rebuilt rsvg-convert and librsvg
2.61.1 offline using the source, Rust 1.96.0 and 348 locked archives
checked for #424. Both SDK reference hashes match the dev68 ELF inventory.
The converter needed the SDK loader and libraries because the guest alone
lacked libxml2.so.2. The library build used cargo rustc with capi and
pixbuf directly, without the upstream cargo-c packaging step.

The CLI and a separate C probe using rsvg_handle_get_pixbuf rendered a
96 by 64 SVG with a gradient, path and circle. Each rebuilt output matched
its own SDK PNG byte for byte. This checks one rendering case only.

| Stripped file | Rebuilt bytes | Reference bytes |
| --- | ---: | ---: |
| rsvg-convert | 15,686,368 | 15,694,336 |
| librsvg-2.so.2 | 13,991,088 | 13,354,304 |

The converter code sections have equal length but different offsets.
The library code sections differ in length. Neither file qualifies as a
binary match. The #79 comparison count remains 182 of 184.

In the internal release-review/dev68-rsvg-elf directory, verify review.sha256
(SHA-256 9aa3ae85d94c7529ef5ddc44b39fe996e94de676ffa72be8bc6b5780ff174e1b),
then run sha256sum -c review.sha256 and python3 verify.py to recheck the
archived image pairs, dimensions and rebuilt file hashes.

#### Static archive follow-up for #523

Upstream rsvg/meson.build links a Rust static archive into the shared
library. Repeating that step manually with SDK GCC, GNU ld, the upstream
export list, section garbage collection and symbolic function binding
reduced the stripped size to 13,366,592 bytes. The link explicitly orders
dependencies to match the reference. All 13 NEEDED entries and the names
and nm symbol types of all 55 defined dynamic exports match. This does
not establish ABI compatibility.

A clean offline rebuild passed the vendor path mapping through a rustc
wrapper instead of RUSTFLAGS. Both size differences persisted. The library
code section starts at the reference offset 0x125070 but is 0x29f0 bytes
longer. The converter still differs by 7,968 bytes. Both PNG comparisons
passed again. Keep both ELF comparisons open.

In the same internal directory check static.sha256 against
e76310a563cc6067971b2c616f0e99c3cf882071f17c4669a4fc2ee03b864909
and run sha256sum -c static.sha256. Extract static.tar.gz and alt.tar.gz
separately because both contain p523/meson.so. Compare the latter
archive's p523/meson.png and p523/alt.png with p523/ref-lib.png and
p523/ref.png respectively in libs.tar.gz.

### Dev68 GJS console and library

For #521, SDK 187 GCC rebuilt GJS 1.80.2 from
`46a4ae6d484af6161bc05c05e179290f7a847951` with SpiderMonkey 115,
Meson and `-O3`. Automatic Sysprof detection produced a library
45,416 bytes larger than the retained file. The retained library
reports profiling disabled. Reconfiguring with `-Dprofiler=disabled`
reproduced the 1,463,184-byte library and 23,160-byte console.

Replay compares both stripped files after normalizing the GNU build
IDs and checked SDK stage RUNPATH entries. The console's build path
also includes `$ORIGIN/`. Neither retained file has an active RPATH
or RUNPATH. A one-byte code change fails comparison in each file.

The disposable guest loaded the SDK and rebuilt pairs separately
with the private typelib from #412. Both read UTF-8 text through a
GIO memory stream, checked end of stream and resolved a JavaScript
promise from a GLib idle callback. A separate Wayland module mapped
a GTK 4 toggle button and received both state changes. These probes
do not cover the full upstream suite or D-Bus integration.

From `release-review/dev68-gjs-elf/`, keep sibling dev67, dev68-gjs and dev68-elf.
Verify the nine companion files and repeat the offline comparison.

```sh
printf '%s  %s\n' ca71bc1d14aa1183fdb0e5f352e66136d3aaa7b4a65b2b8150eeed9b8d163ee9 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 GSound

For #462, SDK 187 GCC and Vala rebuilt libgsound and gsound-play from
`95d36d60cf53e0e7c5d5325e0f1f4fc765a611ae`. The CLI used the SDK
GSound VAPI and Vala source locations. Both stripped copies matched
after accounting for GNU build IDs and build RUNPATH entries. Replay
checks the runtime hashes, rejects a changed code byte in each copy and
checks the recorded CLI results. This leaves 68 ELF paths under #79.

In the disposable guest, gsound-play resolved the rebuilt library,
printed help and rejected an unknown option. A two-loop WAV request
through ALSA's null device completed without diagnostics. An invalid
backend printed `Error: No such driver` but returned zero. Check the
output as well as the exit status. Audible playback remains open in #107.

From `release-review/dev68-gsound/`, keep sibling dev67 and dev68-elf.
Verify the four companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 217348319fa08a919a1325fcf430d91240a32a49b4b47eed0ef0626d4c508054 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 atkmm

For #503, SDK 187 GCC rebuilt atkmm 2.36.3 from
`75f79502f700614a3c35d9c4eaa4c395ac6c7d66` with Autotools
maintainer mode, C++17 and `-O0`. The initial link omitted the
SDK stage directory. Linking with the original RUNPATH reproduced
the runtime byte for byte after stripping, including its build ID.
Replay checks the source archive and rejects a one-byte code change.

The retained libatkmm-2.36.so.1.1.0 has an active DT_RUNPATH of
`/build/gnome-46-2404-sdk/stage/usr/lib`. Replay verifies all 184
runtime hashes against the pinned ELF inventory and checks their
dynamic tables. Only atkmm has an active RPATH or RUNPATH in that
set. The comparison preserves this path. It does not establish
how the application snap resolves dependencies at runtime.

A C++ probe loaded the rebuilt binding and created an empty ATK
state set. It checked duplicate insertion, simultaneous focusable
and focused states, removal of focus while retaining focusability,
and clearing the set. Screen reader behavior remains untested here.

From `release-review/dev68-atkmm/`, keep sibling dev67 and dev68-elf.
Verify the six companion files and repeat the offline comparison.

```sh
printf '%s  %s\n' 2b43989c4fff332fc06158b555a6717eda60790fc8190ae333a4d2a9c8e641f2 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 libwacom

For #464, SDK 187 GCC rebuilt libwacom and both installed listing tools
from `0750361c048f423faa9651bdaf1b742118db4099`. All three stripped
copies matched after accounting for GNU build IDs and build RUNPATH
entries. Replay checks runtime hashes, rejects a changed code byte in
each copy and checks the recorded database output. This leaves 65 ELF
paths under #79.

The installed tool listed 1,204 device matches from the disposable
guest database. The source-tree tool listed 1,191 from the retained
source database. Both used the rebuilt library. Both YAML lists parsed
with nonempty names and included Wacom vendor 0x056a. These counts
describe separate database versions. Local enumeration found no known
device, so physical tablet input remains untested.

From `release-review/dev68-wacom/`, keep sibling dev67 and dev68-elf.
Verify the four companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 0b3903d57a2bfe602bb8b8a6508154aeaf60aa050a5eff94f5f78a9e28f9089d review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 cairomm and pangomm

For #501, SDK 187 GCC rebuilt cairomm 1.18.0 from
`e0bad547705348657d09db4c9375833d8890cf54` and pangomm 2.56.1
from `004c661ded6e37e38b92f2c90bdafa90aabcd615`. Meson used
optimization 3 and debug enabled. Only pangomm used maintainer
mode. Two cairomm objects embedded the SDK include path for
stl_vector.h. Recompiling context.cc and surface.cc with GCC's
macro prefix mapping restored the original /usr/include/c++ prefix.

After linking with the stage paths and stripping copies, only GNU
build IDs and build RUNPATH entries differed. Replay checks source
and runtime hashes, validates the paths and rejects a one-byte
change to the code in each library.

A C++ probe loaded both rebuilt libraries and drew FluffyOS on a
320 by 96 white ARGB surface. The layout measured 65 by 23 pixels.
The probe counted 409 pixels below the intensity threshold of 240
and checked their positions against the layout with a two-pixel
margin. This offscreen check does not qualify display hardware.

From `release-review/dev68-drawmm/`, keep sibling dev67 and dev68-elf.
Verify the eight companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 5ef3073966bfcc7afa71a886dfb59469755620f3b61883fb00a588a6860f15fd review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 libepoxy

For #466, SDK 187 GCC rebuilt libepoxy with EGL and GLX enabled from
`c84bc9459357a40e46e2fec0408d04fbdde2c973`. The stripped library
differed only in its GNU build ID. Offline replay verifies the runtime
hash, rejects a changed code byte and checks the recorded test results.
This leaves 64 ELF paths under #79.

On the disposable guest's XWayland display, Mesa llvmpipe provided
software rendering. Sixteen upstream tests passed, including GLES2
without GLX. The remaining test, `egl_gles1_without_glx`, skipped with
exit 77 because EGL could not create a GLES1 context even with the SDK
GLES1 library on the search path. Hardware acceleration and GLES1
remain unverified.

From `release-review/dev68-epoxy/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 7bcd99310770ab81cced2a8d574ba1732c66d537a6de8afd1df0c5f9e889834f review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 glibmm and giomm

For #499, SDK 187 GCC rebuilt glibmm 2.84.0 from
`2b3b3856564ea702cf244ed85fb06a654a95259c`. The disposable guest
used the SDK mm-common templates, Autotools maintainer mode,
C++17 and `-O0` with documentation disabled. The final giomm
link omitted libtool's temporary glibmm directory from RUNPATH.

Stripped copies of libglibmm, libgiomm and libglibmm_generate_extra_defs
matched the runtime byte for byte, including GNU build IDs. Replay
checks the retained archive and runtime hashes, requires exact equality
and rejects a one-byte change to each executable code section.

A C++ probe loaded the rebuilt glibmm and giomm libraries. It checked
a six-character, seven-byte UTF-8 string, its uppercase conversion,
a memory stream round trip, end of stream and close. The comparison
covers the extra definitions library without exercising its generator.
The full upstream test suite was not run.

From `release-review/dev68-glibmm/`, keep sibling dev67 and dev68-elf.
Verify the six companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 727c45448e03eb47b2e9b60b6f5ea8f259cd42bde8c493a1c0db1dea3bd94cde review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 librest

For #468, SDK 187 GCC rebuilt librest and librest-extras from
`f07d28f4bd7999c9d0c2bac60e7130a136f07b74`. Both stripped libraries
matched after accounting for GNU build IDs and build RUNPATH entries.
Offline replay verifies runtime hashes, rejects a changed code byte in
each library and checks the recorded results. This leaves 62 ELF paths
under #79.

The disposable guest supplied libkeyutils and libunistring for linking
the test executables only. The build log records their hashes. The XML
program and 13 TAP cases passed, covering parameters, serialization,
loopback requests, continuous and threaded responses, and Flickr URL
construction with fixture values. External services were not tested.

From `release-review/dev68-rest/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 471ddce857f87acf3cc09a5df49799d4a9993ebe665eae6877733ab5695dd80d review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 ELF reconciliation through PR #469

For #470, `through469.tsv` retains all 103 earlier matches from #453
and adds 19 distinct matches from FriBidi through librest. Of the 184
runtime paths, 122 matched under the comparison rules below. The
[62 pending paths](dev68-pending-through469.txt) are a snapshot for
#79. Each line is relative to the runtime root.

| Comparison | Paths |
| --- | ---: |
| Identical bytes | 1 |
| GNU build ID differs | 8 |
| GNU build ID and build RUNPATH differ | 111 |
| Same two differences after stripping debug information from reference copies | 2 |
| Pending | 62 |

From `release-review/dev68-ledger469/`, keep the earlier #453 replay
inputs, dev68-ledger453 and the six newer companion directories listed
in inputs.sha256. Replay checks 21 manifests and their files before and
after running the base ledger and 20 comparison groups. It checks the
prior matches, rejects duplicate and altered records, and compares the
regenerated table and pending list with the retained files. These are
binary comparisons only. Functional and release checks remain separate.

```sh
printf '%s  %s\n' ca66582528ad2a7315877289314b2cc26faecb555f203bdc23a558dfc9d701b8 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 Ayatana libraries

For #497, SDK 187 GCC rebuilt Ayatana IDO 0.10.4 from
`f968079b09e2310fefc3fc307359025f1c74b3eb` and AppIndicator 0.5.94
from `31e8bb083b307e1cc96af4874a94707727bd1e79`. CMake selected
Release and ignored the recipe's debug and optimization variables.
The build mapped source paths to the SDK parts directories, omitted
build RPATH and placed GdkPixbuf after Cairo in the IDO link command.
Both stripped copies matched byte for byte including build IDs.
Replay verifies source and runtime hashes, compares every byte and
rejects a one-byte code mutation in each library.

With GTK on Wayland and an isolated session bus, the guest toggled
an IDO menu switch on and off and checked a new indicator's ID and
passive status. AppIndicator logged a deprecation warning. The
probe did not verify tray presentation or interaction. Upstream
tests and AppIndicator Vala and Mono bindings were disabled.

From `release-review/dev68-ayatana/`, keep sibling dev67 and dev68-elf.
Verify the six companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 1d017f5ab300e921a13d030b4993fb1879d7c572be27a0722048a8ef29761cd1 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 libnotify

For #472, SDK 187 GCC rebuilt libnotify from
`8b35b6b74e4af71a20b024330b71ce0daf6c022f`. The stripped copy
matched the runtime after accounting for the GNU build ID and build
RUNPATH. Replay checks the runtime hash, rejects a changed code byte
and checks the recorded notification IDs. This leaves 61 ELF paths
under #79.

In the disposable guest, notify-send resolved the rebuilt library.
Plasma 6.6.6 returned the same positive ID for a transient notification
and its replacement. The D-Bus close request succeeded. This checks
server responses only. Popup appearance and screen reader announcements
remain unverified by this test.

From `release-review/dev68-notify/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 2d6940cd9dbc779aea08e7b14d20d000215ee6b18902f836db5ec4eabc73c0e1 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 libsecret and secret-tool

For #495, SDK 187 GCC rebuilt libsecret 0.21.7 and secret-tool from
`0936f740c02b60f02657729cd99f581db4517a41`. Meson used optimization
3, debug enabled and libgcrypt. This binary check omitted manual
pages, API documentation, introspection and Vala binding generation.
The build log retains an upstream warning about an unchecked write
result in secret-tool.

After linking with the SDK stage path and stripping copies, only
GNU build IDs and build RUNPATH entries differed. Replay checks
the source and runtime hashes, validates the paths and rejects
a changed code byte in each file.

With the session bus address set to a nonexistent guest socket,
all 11 upstream value tests and 12 attribute tests passed. The CLI
resolved the rebuilt library, printed usage and returned failure
with no arguments. No real keyring or desktop service was exercised.

From `release-review/dev68-libsecret/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 72bb4b30cb343f2c736e1cd1518eeabc741c188a7b2cd18446ac17821b7bef75 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 libdazzle

For #474, SDK 187 GCC rebuilt libdazzle and dazzle-list-counters from
`03933375700e8c5463ae02a54c31dbc29c6f6804`. The final links placed
GdkPixbuf after Cairo and selected SDK libm explicitly. Both stripped
copies matched after accounting for GNU build IDs and build RUNPATH
entries. Replay checks runtime hashes, rejects a changed code byte in
each copy and checks the recorded values. This leaves 59 ELF paths
under #79.

In the disposable guest, a fixture and the counter tool both loaded
the rebuilt library. The tool read 17 by process ID and 42 by shared
memory path after the fixture added 25. It rejected process ID zero.
This check covers counters only. It does not exercise Dazzle widgets.

From `release-review/dev68-dazzle/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' cb8d2d33b5f988fe8a6040eb2a1bc63d231ed75d192a53bcd0fb1ba23d14b6d9 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 Clutter and Clutter-GTK

For #492, SDK 187 GCC rebuilt Clutter 1.26.4 from
`fd85623d34a54b3f5607011086cf19cb2c756a6a` and Clutter-GTK 1.8.4
from `77483ba46384adde76f6c4599eae77eeec852c56`. Meson used
optimization 3 and debug enabled. Clutter introspection generation
was disabled. The build mapped source macros to `../src/`, used
SDK libm and reproduced the original dependency and stage path order.
Only GNU build IDs and build RUNPATH entries differed after stripping
copies. Replay verifies the source and runtime hashes, checks the
expected path and rejects a one-byte code mutation in each library.

In the disposable desktop with software rendering, the X11 probe
mapped a GtkClutterEmbed and checked a child actor's parent and width.
On Wayland, both the original and rebuilt pairs reached the actor
assertions but logged a critical error creating a dummy surface
because the compositor did not support wl_shell. Replay checks both
logs for this failure. An earlier forced Wayland backend probe timed
out after 60 seconds. Rendering and impact on applications inside
their snap environments remain open under #493.

From `release-review/dev68-clutter/`, keep sibling dev67 and dev68-elf.
Verify the eleven companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' a898082408550b0896ec62791708c757a79133fa0e8ba126129c584db4759b9c review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 geocode-glib

For #476, SDK 187 GCC rebuilt geocode-glib with libsoup 3 from
`210abe69d68e38947106f4680631c369b0c23189`. The stripped library
matched after accounting for its GNU build ID and build RUNPATH.
Replay checks the runtime hash, rejects a changed code byte and checks
the recorded test results. This leaves 58 ELF paths under #79.

The disposable guest supplied libkeyutils and libunistring for test
linking. The first run stopped at a missing Czech locale. After generating
Czech, Swedish, French and British English locales in the test directory,
all 28 upstream cases passed across the Geo URI, mock backend and API
suites. These fixture tests do not establish live provider availability.

From `release-review/dev68-geocode/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 36f5c8dfc036b64ee7faa0f35c5c0fb5fee6d74293175ab597b589434f919e6a review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 Cogl

For #490, SDK 187 GCC rebuilt Cogl 1.22.8 from
`c2e25cef6bd7b3f12c8625f82956388e419cd046` in the disposable guest.
Autotools used the SDK GLib libraries during configuration and
gtk-doc-tools 1.35.1-1 for build rules. GL, GLES2, Wayland, KMS
and Xlib were enabled. Introspection generation was disabled.

The initial optimized build passed arithmetic checks but differed
from the runtime. Rebuilding at `-O0`, matching dependency order,
using SDK libm and omitting libtool's temporary library path
reproduced the stripped GLES2, Pango and Path libraries byte for
byte. Only the GNU build ID differs for the core library. Replay
checks all four runtime hashes, requires exact equality for the
three matches and rejects a changed code byte in each library.

All four copies loaded. RGBA bytes (17, 102, 204, 255) converted
to the expected normalized channels. Translating (1, 2, 3, 1)
by (3, -4, 2) yielded (4, -2, 5, 1). These CPU checks leave
rendering and physical GPU qualification open.

From `release-review/dev68-cogl/`, keep sibling dev67 and dev68-elf.
Verify the eight companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 65b5ac4ed65bc21c8305a01967e568077e2b797d4cdee527b02f35a02d442fdd review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 GNOME Games support

For #478, SDK 187 Vala and GCC rebuilt libgnome-games-support-2 from
`a49fac87278fa67a9c44d05185ee5073650c13fb`. Enabling Vala source
locations reproduced the paths in the runtime. The stripped copy
matched after accounting for its GNU build ID and build RUNPATH.
Replay checks the runtime hash, rejects a changed code byte and checks
all five recorded test names. This leaves 57 ELF paths under #79.

The disposable guest linked the upstream score tests against the rebuilt
library and SDK libgee. In a fresh XDG data directory, the tests passed
file creation, saving, import from a score directory, history import and
missing history handling. The suite removed its test directory. These
checks do not cover Steam, Proton or gameplay.

From `release-review/dev68-games/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 36f9ef4a2ec417a3811d314c8880e14723085a768c62cd398ba0ee305f61fd82 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 p11-kit

For #488, SDK 187 GCC rebuilt p11-kit 0.25.9 from
`b45e7e8f90766c8e7a90bb74b378b2787df2dade` with pkcs11-json
`923a0022ca2d9f74291444d27bd0d8f95da9d8ba`. Meson used prefix
`/usr`, optimization 3, debug enabled, internal hashing and
`/etc/ssl/certs/ca-certificates.crt` as the trust path.
The SDK recipe disables upstream tests.

The first link included a temporary SDK libffi directory in RUNPATH.
Relinking without that directory and stripping copies left only GNU
build ID differences for libp11-kit and the client module. The CLI,
remote helper and server also had a build-only `$ORIGIN/` RUNPATH.
Replay verifies the source and runtime hashes, checks the path before
normalizing its dynamic entry and rejects a code mutation in each file.

In the disposable guest, the CLI resolved the rebuilt library, printed
help and rejected an invalid command. These checks cover no token
operations, remote sessions or trust-store behavior. #79 remains open.

From `release-review/dev68-p11/`, keep sibling dev67 and dev68-elf.
Verify the six companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 880afa82d89fff2d5b77d52d9562915b9792824950217d10a706a6a80248f187 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 libgweather

For #480, SDK 187 GCC rebuilt libgweather with libsoup 3 from
`b763fc4e7b226b777d8cd51153230f45acfa0a43`. The stripped library
matched after accounting for the GNU build ID and build RUNPATH.
Replay verifies the runtime and SDK location database hashes, rejects
a changed code byte and checks the recorded station results. This
leaves 56 ELF paths under #79.

In the disposable guest, the rebuilt shared library found LSZH and
LSGG in Switzerland and rejected an invalid station code. Both stations
survived serialization and deserialization. The library reported zero
distance from LSZH to itself and 228.30 km between the stations in
both directions. This offline fixture does not test live forecasts.

From `release-review/dev68-weather/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 69c34fe27d4ba5318e0c6effcd0948c5af20bf075efda2bfaaa76b3a54c3fb28 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 GTK 4 libraries and tools

For #486, SDK 187 GCC rebuilt GTK 4.18.6 from
`4f34f49bc8ce1b04118f7b3d52b26c8aef3d8405`. The 11 files cover
libgtk-4, seven tools, two print backends and the GStreamer module.
After stripping copies, only GNU build IDs and build RUNPATH entries
differed. Replay checks the runtime hashes, compares the remaining
bytes and rejects a one-byte code mutation in every file.

The guest used Meson with optimization 3, debug enabled and
introspection disabled. It reused the GTK 3 workspace for CUPS
and colord headers. Shaderc 2023.8-1build1 compiled Vulkan shaders.
The SDK scanner reported 1.22 despite 1.23 metadata. A separate
1.23.0 scanner generated 46 files with only version comments,
one deprecation comment and 23 stdbool includes differing.
The SDK client headers matched the checked 1.23.0 sources.

Six initial links failed on transitive LZO resolution. The final
links searched the guest library directory for indirect dependencies,
restored Wayland and HarfBuzz link order and reproduced the stage
and subproject paths. The build used /usr for X11 and ISO codes
and the source commit prefix for the inspector. The static GTK copy
in the SVG encoder needed Ubuntu libepoxy0 1.5.10-1build1 for
the original dynamic symbol order.

The Wayland settings query reported Breeze and Noto Sans. The encoder
produced a 32 by 32 PNG with warnings about unsupported metadata.
Both print modules and the media module loaded with the SDK player
library available. Printing, playback and Broadway sessions remain
untested. This evidence covers only these files under #79.

From `release-review/dev68-gtk4/`, keep sibling dev67 and dev68-elf.
Verify the ten companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' bc7c7632c7e67c5ee729cb87a5468dbe8aabb10f2c8f8622fec56c0914e55871 review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 libpsl

For #482, SDK 187 GCC rebuilt libpsl and psl from
`ba4c49a205408845834b1648ad23c15ee09f722b` with list revision
`5db9b65997e3c9230ac4353b01994c2ae9667cb9`. The guest supplied
libunistring 1.3-2build1 and matching archive-verified headers. The
generator used the SDK library's recorded list timestamp (1781291672)
and source path in an isolated mount. The SDK library hash matched the
runtime. This reconstruction depends on those metadata inputs.

After stripping, only the GNU build ID differed for the library.
The tool also differed in build RUNPATH. Replay checks both source
archives, runtime hashes and recorded results, and rejects a changed
code byte in each file. This leaves 54 ELF paths under #79.

All 78 active list fixtures passed with lowercase domain inputs.
The rebuilt CLI handled ordinary, exception and wildcard rules with
both built-in and file-loaded data. This tests the retained list only.

From `release-review/dev68-psl/`, keep sibling dev67 and dev68-elf.
Verify the five companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' c7f22e3190fa6efec33af026bffe2f071659575c66d067ab2d7305163fb7515f review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

### Dev68 GTK 3 libraries and tools

For #484, SDK 187 GCC rebuilt GTK 3.24.50 from
`93f05958bd683cb573236bd2a4cede68160595ca`. The 11 paths cover GTK,
GDK, GAIL, five tools and the CUPS, file and LPR print backends. The
13 input modules recorded under #417 are excluded. After stripping
rebuilt copies, only GNU build IDs and build RUNPATH entries differed.
Replay checks each runtime hash and rejects a changed code byte in
each pair. This leaves 43 ELF paths under #79.

The build used the SDK recipe's debug setting, its Wayland GLES fallback
patch and headers generated from the retained Wayland 1.22 source.
The guest used checksum-verified Ubuntu CUPS, raster and colord headers.
The final compile restored the original GLib source prefix and system
data paths. The link used SDK libm and the original stage path. The
companion retains compiler warnings, including CUPS deprecations.

In the disposable Wayland session, gtk-query-settings reported Breeze
and Noto Sans. The symbolic SVG encoder produced a 32 by 32 PNG and
rejected zero dimensions. All three print modules and GAIL loaded.
No print jobs were submitted. Tool version and help checks do not
qualify application launching or a Broadway session.

From `release-review/dev68-gtk3/`, keep sibling dev67 and dev68-elf.
Verify the nine companion files and repeat the offline comparisons.

```sh
printf '%s  %s\n' 6f0f98e648c6a02f6948ab377f14c9eb38ccca24fd781e5024fbd3f8f40162fc review.sha256 |
  sha256sum --strict -c - &&
  sha256sum --strict --quiet -c review.sha256 &&
  python3 -B verify.py &&
  sha256sum --strict --quiet -c review.sha256
```

## Dev68 Calamares provenance

For the [dev68 image](internal-candidate.md#dev68-image), keep both source sets under `release-review/`. The offline image list includes the modified source. The separate [source review](https://github.com/levkev/FluffyOS/issues/378) also checks the Ubuntu inputs needed to run the build helper.

- For a rebuild, use `dev67/corresponding-source/calamares/calamares_3.3.14-0ubuntu25.dsc` and its two adjacent archives. Run `tools/build-live-installer.sh` from image revision `2580af1295ff2508f18e797f288a9f4ea61d60a9` as a regular Kubuntu build user with the descriptor path and an empty output directory as arguments. The helper checks the Ubuntu descriptor digest before adding the four patches.
- For the resulting source, inspect `dev68/corresponding-source/calamares/calamares_3.3.14-0ubuntu25+fluffyos6.dsc`. Both descriptors matched the sizes and hashes of their respective archives. They share the same upstream tarball. The Debian archive added four patches matching the image checkout in the helper's order. Of 34 existing non-directory entries, only the changelog and patch series changed.
- The package controls matched the names, architectures and versions for calamares, calamares-data, libcalamares3.3 and libcalamaresui3.3. Each binary's copyright file matched the source, the inventory digest and the archived notice. The shared SHA-256 is `fbf9f0f3ca69549e14120fc0019bef796cd7e50e440257368efa6735d13e1202`.

Run the following from `release-review/` with MSYS2 Bash and Python 3.14 with Zstandard support. The companion folder is separate from the 372-file image list.

```sh
(
  set -e
  printf '%s  %s\n' \
    de1d76f58441cb66f0524e1a2b3b6eb92204500c18d8cd41b0eb74cfadfa3ec3 dev68-source-review/verify.py \
    c7ddf14a3b60cdf28ae6213ec2c2550348c94cbcec923fc9aa2170cb1880fbd2 dev68-source-review/inputs.sha256 |
    sha256sum --strict -c -
  sha256sum --strict --quiet -c dev68-source-review/inputs.sha256
  python dev68-source-review/verify.py
)
```

These checks establish source and notice consistency for the four replacements. Reproducible binary builds and distribution approval remain separate questions.

## Dev67 provenance

The internal handoff on D: contains the eight upstream source descriptors and every archive they reference for Calamares, Calamares settings, the live chooser, Plasma Welcome, Plasma Workspace, Software Properties, libplasma and the Steam installer package. The corresponding-source directory includes the FluffyOS build helpers and patches for the six modified upstream sources. The project archive identifies the source commit for all nine FluffyOS packages. [Dev67 handoff](internal-candidate.md#dev67-image)

The files under `verification/provenance/` map all 293 pinned package inputs to hash-verified copies on D: and associate the retained sources with their exact installed binary versions. The Kubuntu media checksum verified against the pinned Ubuntu CD Image signing key, and the downloaded base ISO matched that signed checksum. The 2,459 Debian inventory entries matched the image manifest and referenced 1,276 distinct archived notices. Eight of ten distinct Snap payloads had no embedded licence declaration and remain on the review list.

Canonical’s policy was checked on 2026-12-12. It permits internal modifications and describes an approval or licensing route for redistribution of a modified image associated with its marks, including Kubuntu. Package licences also apply. Dev67 remains internal pending the owner’s distribution decision and review of the exact image, upstream marks, and bundled assets. [Canonical intellectual property policy](https://canonical.com/legal/intellectual-property-policy)

### Debian packages and source records

The live image contains 2,166 binaries from the Kubuntu base and 293 pinned package inputs. A disposable Kubuntu guest checked 84 binary and source indexes against seven Ubuntu-signed InRelease files. The snapshots cover the [base image date](https://snapshot.ubuntu.com/ubuntu/20260826T080738Z/dists/resolute/InRelease), [9 December](https://snapshot.ubuntu.com/ubuntu/20261209T160000Z/dists/resolute-updates/InRelease) and [11 December](https://snapshot.ubuntu.com/ubuntu/20261211T180000Z/dists/resolute-security/InRelease). Both architectures of `libxi6` matched in the last snapshot.

| Origin | Binaries | Verification |
| --- | ---: | --- |
| Kubuntu base | 2,166 | Package, architecture, version and source identity matched the signed indexes. Original Debian package bytes were not compared. |
| Pinned Ubuntu packages | 261 | The same identity checks passed. Retained package sizes and SHA-256 hashes also matched Ubuntu's records. |
| Rebuilt Ubuntu packages | 23 | Six upstream source versions matched the retained descriptors. The handoff records the FluffyOS patches and local package hashes separately. |
| FluffyOS packages | 9 | The package source archive identifies commit `b2ba5c2783b73c350876542fc118db54e8db105c`. |

The guest verified 1,285 Ubuntu source descriptors and compared their lists of 2,694 associated files with the signed index records. The 293 pinned inputs use 128 Ubuntu source sets plus the project archive. The handoff already held eight Ubuntu sets. All 120 additional sets were downloaded, hash checked and extracted with `dpkg-source`. Their changelog names and versions matched. LLVM needed a retry on the guest disk after the temporary filesystem ran out of space. Individual uploader signatures could not be verified.

Use `verification/resolute-sources/binary-map.tsv` in the [internal handoff](dev67-handoff.md) to look up an installed package. Follow its descriptor SHA-256 into `source-map.tsv`, `source-files.tsv` and `bundle-locations.tsv` in the same directory. The latter lists the retained Ubuntu sources for the pinned inputs. The additional sets are in `corresponding-source/resolute-inputs/rs-source-327.tar`, grouped by descriptor digest.

The signed release records, compressed indexes, descriptors, scripts and logs are in `verification/resolute-sources/resolute-records.tar.gz`. For the remaining base-only sources this provides a retrieval record. Full archive retention for those sources and redistribution review remain open. [Verification issue #327](https://github.com/levkev/FluffyOS/issues/327)

## Approval record

Before public distribution, record project license choices, permissions and origin for supplied and derived artwork, a product-name review, and the approved plan for the base image, source obligations and any proprietary payloads. Keep the exact reviewed image hash with these decisions. [Release review issue](https://github.com/levkev/FluffyOS/issues/79)
