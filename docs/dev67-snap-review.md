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
