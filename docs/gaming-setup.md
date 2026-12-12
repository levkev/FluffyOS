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

In Fluffy Hub, open **Games** and choose **Install Heroic** or **Install Bottles** while online. The Hub uses the system Flathub source, checks for apps already installed in either scope, and lets you cancel and retry setup. When installation finishes, choose **Open** in the same list.

On a development guest without Fluffy Hub, use the same system-wide installation:

```sh
flatpak remote-add --system --if-not-exists flathub https://dl.flathub.org/repo/flathub.flatpakrepo
flatpak install --system flathub com.heroicgameslauncher.hgl com.usebottles.bottles
```

If you install a launcher separately while Games is open, choose **Refresh launcher status**. Steam, Heroic and Bottles manage their own downloads, runtimes, sign-ins and application settings after launch.

- [Heroic installation options](https://www.heroicgameslauncher.com/downloads)
- [Bottles installation documentation](https://docs.usebottles.com/getting-started/installation)

## Play from the couch

Open **Couch mode** from Games in Fluffy Hub, the desktop Game Library card or the Desktop layout dialog. Open **Pair a Bluetooth controller**, **Test a game controller** or **Choose an audio device** to prepare your setup in KDE System Settings. Then choose **Open Steam Big Picture**. Use Tab or the arrow keys to move between the setup actions in the Hub.

Steam handles sign-in, Steam Input and the controller interface. In Steam’s Power menu, choose **Exit Big Picture Mode** to return to the desktop. While signed out, use **Minimize Steam** or **Exit Steam**. [Steam Big Picture support](https://help.steampowered.com/en/faqs/view/3725-76D3-3F31-FB63)

## Track a game session

Fluffy Hub’s **Games** tab and the Plasma System card share the same Gaming mode selector. **Auto** is the default and follows game sessions started through `fluffy-track-game`. **On** holds the FluffyOS request even with no game running. **Off** releases that request and keeps tracking sessions. Games and other apps may have their own GameMode requests.

Start an installed native game using its normal executable and arguments:

```sh
fluffy-track-game supertux2 --window
```

For a Steam title, add `fluffy-track-game %command%` to that game’s Steam launch options. The wrapper groups the game and its child processes in a systemd user scope so Auto can follow a game that outlives its launcher. It does not install a runner or change existing game settings.

**Gaming readiness** reports the first available Vulkan device, the GLX renderer, the 32-bit Vulkan loader’s presence, and current display and storage information. Software rendering and untested 32-bit runtime support are shown explicitly.

See [Feral GameMode](https://feralinteractive.github.io/gamemode/) and [systemd scopes](https://www.freedesktop.org/software/systemd/man/latest/systemd.scope.html).

## Browse installed games

Open **Game Library** from Fluffy Hub or the Plasma desktop card. Both views use the same local library. The full view offers search, favorites and recent launch requests. The desktop card shows a short list and opens the full view.

FluffyOS reads visible desktop entries in the **Game** category and Steam’s local installed-app manifests, including registered external Steam libraries. It omits Steam compatibility runtimes and unfinished installs. A Steam entry launches through Steam. Other desktop entries use the system desktop launcher within a tracked game scope. Steam titles can opt into automatic game-session tracking through their Steam launch options.

Refresh the library when a launcher installs or removes a game, or after mounting a library drive. If Steam has not created a usable local library, the Hub reports that state and keeps the Steam launcher accessible from Games. Heroic and Lutris remain available through their own clients.

See [GIO DesktopAppInfo](https://docs.gtk.org/gio-unix/class.DesktopAppInfo.html) and the [Steam URI protocol](https://developer.valvesoftware.com/wiki/Steam_browser_protocol).
