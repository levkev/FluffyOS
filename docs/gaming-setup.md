# Gaming setup on Kubuntu 26.04 LTS

Use Ubuntu's native Steam installer. It handles the first-run client download and opens Valve's sign-in in Steam. The `steam-devices` package supplies controller and device rules. Steam manages its Proton versions and games.

On an x86-64 Kubuntu 26.04 test guest with the standard Ubuntu repositories, including Multiverse, install the native requirements:

```sh
sudo dpkg --add-architecture i386
sudo apt update
sudo apt install steam-installer steam-devices flatpak plasma-discover-backend-flatpak gamemode mangohud
```

On this project's Mesa-based QEMU guest, also install the matching 32-bit OpenGL and Vulkan drivers:

```sh
sudo apt install libgl1-mesa-dri:i386 mesa-vulkan-drivers:i386
```

On other GPUs, use the 32-bit graphics userspace for the active host driver. Keep GameMode and MangoHud opt-in.

Install Heroic and Bottles for the current user from Flathub:

```sh
flatpak remote-add --user --if-not-exists flathub https://flathub.org/repo/flathub.flatpakrepo
flatpak install --user flathub com.heroicgameslauncher.hgl com.usebottles.bottles
```

Open **Games** in Fluffy Hub, then choose **Refresh launcher status** after installing the apps. Steam, Heroic and Bottles manage their own downloads, runtimes and application settings. An installed launcher still needs any first-run setup, runtimes or account sign-in requested by its upstream client.

- [Heroic installation options](https://www.heroicgameslauncher.com/downloads)
- [Bottles installation documentation](https://docs.usebottles.com/getting-started/installation)

## Track a game session

Fluffy Hub’s **Games** tab and the Plasma System card share the same Gaming mode selector. **Auto** is the default and follows game sessions started through `fluffy-track-game`. **On** holds the FluffyOS request even with no game running. **Off** releases that request and keeps tracking sessions. Games and other apps may have their own GameMode requests.

Start an installed native game using its normal executable and arguments:

```sh
fluffy-track-game supertux2 --window
```

For a Steam title, add `fluffy-track-game %command%` to that game’s Steam launch options. The wrapper groups the game and its child processes in a systemd user scope so Auto can follow a game that outlives its launcher. It does not install a runner or change existing game settings.

**Gaming readiness** reports the first available Vulkan device, the GLX renderer, the 32-bit Vulkan loader’s presence, and current display and storage information. Software rendering and untested 32-bit runtime support are shown explicitly.

See [Feral GameMode](https://feralinteractive.github.io/gamemode/) and [systemd scopes](https://www.freedesktop.org/software/systemd/man/latest/systemd.scope.html).
