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

For Snaps, `snap-licenses.tsv` ties each embedded declaration to an exact payload hash and revision. A blank declaration needs manual review. Review staged components and their sources before approving redistribution. [Dev40 Snap evidence](https://github.com/levkev/FluffyOS/issues/117)

## Approval record

Before public distribution, record project license choices, permissions and origin for supplied and derived artwork, a product-name review, and the approved plan for the base image, source obligations and any proprietary payloads. Keep the exact reviewed image hash with these decisions. [Release review issue](https://github.com/levkev/FluffyOS/issues/79)
