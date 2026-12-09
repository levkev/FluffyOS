# 0001 Use Kubuntu LTS and native KDE integration

Accepted on 2026-12-09 for the package-on-Kubuntu prototype.

Use the Kubuntu 26.04.1 amd64 desktop image and retain its supported Plasma Wayland session, Ubuntu kernel and APT sources. Keep Kubuntu's OS identification in the prototype and give the FluffyOS experience separate metadata. The base image and observed package versions are recorded in [the base manifest](../../config/base-manifest.json).

Use KDE global themes, colour schemes, native panels and plasmoids for Fluffy Neon. Build Fluffy Hub with Qt Quick and Kirigami. Test panel placement and material capabilities against the installed Plasma session before exposing controls. Keep Steam and Proton, Heroic, and Bottles as owners of their own game or app environments. Fluffy Bridge will use Bottles for supported generic Windows apps.

Build project components as Debian packages and verify ownership, installation, upgrade, removal and reset behavior in a VM. Select and validate the derivative image build workflow before the ISO milestone.

Sources

- [Kubuntu LTS release and support](https://kubuntu.org/download/)
- [Kubuntu 26.04 release notes](https://kubuntu.org/news/kubuntu-26-04-release-notes/)
- [KDE Plasma extensions](https://develop.kde.org/docs/plasma/)
- [KDE Kirigami development](https://develop.kde.org/docs/getting-started/kirigami/)
