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
