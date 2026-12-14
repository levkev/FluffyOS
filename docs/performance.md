# Compare desktop performance

Use the same machine, Kubuntu release, kernel, drivers, power profile, display resolution and refresh rate for all measurements. Record the exact base and FluffyOS builds. Use a clean Kubuntu installation as the control and recorded FluffyOS settings for the other samples.

| Profile | Desktop state |
| --- | --- |
| Stock | Standard Kubuntu Plasma desktop with the normal services for this machine |
| Neon | Shipped Fluffy Neon defaults, static wallpaper, normal motion, tinted cards and the default widgets |
| Reduced | Fluffy High Contrast, Reduced motion and the same visible widgets |
| Gaming | Start the recorded workload using its owning launcher. Confirm the tracked session and GameMode request and record which decorative features are paused. |

Let the desktop settle after login and package updates. Close optional apps. For the stock, Neon and Reduced profiles, take three 60-second samples with the same visible desktop and no input during each window. Repeat the idle sample in the effective gaming state, with the workload measurement kept separately.

```sh
sudo python3 tools/measure-desktop-idle.py neon > neon-run-1.json
```

The sampler reads the aggregate CPU counters before and after the window, and proportional set size once at the end. CPU is reported as a percentage of one logical CPU. PSS divides shared mapped pages among processes. The report includes PSS inside Plasma, KWin and shared services. It excludes graphics memory and kernel allocations. Compare medians and keep the individual runs so transients remain visible. [Linux proc filesystem documentation](https://www.kernel.org/doc/html/latest/filesystems/proc.html#proc-pid-smaps)

For games, use the same game build, settings, launcher, runner, scenario and rendering stack. Warm the shaders and control the thermal state. Record average frame rate, frame-time percentiles and power where measurable. Compare repeated runs, and investigate a sustained regression of about 3% in average performance or a visible frame-time change. Record hardware, tool versions and measurement limits alongside the results.

Virtual results cover the guest configuration used. Physical GPU, power, VRR, HDR, display and input measurements require corresponding hardware. [Performance qualification issue](https://github.com/levkev/FluffyOS/issues/84)

## Matched virtual desktop baseline

Measured on December 10, 2026, using a clean Kubuntu 26.04.1 installation and a disposable overlay of an offline installation from FluffyOS dev34. Both guests had four vCPUs and 8 GiB in QEMU 11.1.4 with WHPX on an Intel Core Ultra 7 265KF. They used VirtIO video, no network, one 1280 × 800 display at 74.99 Hz and 100% scale, and unlocked Plasma Wayland sessions. Both ran kernel `7.0.0-30-generic`, Plasma Workspace and KWin `4:6.6.6-0ubuntu0.1`, and Mesa `26.0.8-1ubuntu0.3`. Each profile settled for 30 seconds before the first 60-second window. The Reduced profile used the opaque Fluffy High Contrast cards and Instant animation speed.

| Profile | CPU per run (%) | Median CPU (%) | Guest PSS per run (MiB) | Median guest PSS (MiB) |
| --- | --- | ---: | --- | ---: |
| Stock Kubuntu | 10.37, 0.38, 1.50 | 1.50 | 1445.33, 1441.67, 1464.15 | 1445.33 |
| Fluffy Neon | 1.13, 2.12, 1.12 | 1.13 | 1310.65, 1309.02, 1309.05 | 1309.05 |
| High Contrast and Instant | 1.12, 1.10, 1.15 | 1.12 | 1320.66, 1320.83, 1319.70 | 1320.66 |
| Gaming Mode with KMines | 1.10, 1.07, 1.00 | 1.07 | 1360.29, 1360.33, 1360.32 | 1360.32 |

Median per-process PSS in MiB.

| Profile | Plasma Shell | KWin | ksystemstats | FluffyOS gaming service | KMines |
| --- | ---: | ---: | ---: | ---: | ---: |
| Stock Kubuntu | 326.87 | 125.85 | – | – | – |
| Fluffy Neon | 344.84 | 114.92 | 6.87 | 3.10 | – |
| High Contrast and Instant | 350.50 | 114.95 | 6.91 | 3.12 | – |
| Gaming Mode with KMines | 350.24 | 117.08 | 6.89 | 3.11 | 55.27 |

The CPU intervals overlapped across profiles. Stock's first interval reached 10.37% of one vCPU, while its next two were 0.38% and 1.50%. Background memory differed between the installations. In the first stock and Neon samples, the Discover notifier accounted for 146.80 and 40.35 MiB respectively, and PackageKit for 42.18 and 11.67 MiB. Those differences limit what the aggregate PSS comparison can establish about the theme. Plasma Shell and KWin are listed separately to show some of the memory attributed to the desktop itself.

The gaming run used Fluffy Neon with normal motion and a tracked KMines session. GameMode was owned and Gaming Mode was effective at the start and after each sample. Dev34 still sampled the decorative CPU and RAM card, so this row represents effective policy with polling active. The dev36 follow-up below repeats the workload with both desktop subscriptions paused. [Sensor polling issue](https://github.com/levkev/FluffyOS/issues/86)

The laptop power, native GPU and repeated game frame-time comparisons remain open. [Performance qualification issue](https://github.com/levkev/FluffyOS/issues/84)

## Dev36 gaming with desktop readings paused

The dev36 ISO was installed offline in a fresh 40 GiB QEMU WHPX guest. An overlay of that installation used the same four vCPUs, memory, operating system components and single display as the dev34 virtual baseline. KMines was opened using the desktop Game Library. The System card showed that both readings were paused, and the D-Bus policy confirmed that the game scope and GameMode stayed effective across all three one-minute samples.

| Profile | CPU per run (%) | Median CPU (%) | Guest PSS per run (MiB) | Median guest PSS (MiB) |
| --- | --- | ---: | --- | ---: |
| Dev36 Gaming Mode with KMines | 0.32, 1.33, 0.27 | 0.32 | 1357.67, 1354.12, 1354.14 | 1354.14 |

Compare these samples with the dev34 KMines run above. The measurements include the game and the complete guest, with background process differences between the installations. A physical frame-time or power conclusion requires repeated native workload measurements. [Dev36 image qualification](https://github.com/levkev/FluffyOS/issues/90), [performance qualification](https://github.com/levkev/FluffyOS/issues/84)
