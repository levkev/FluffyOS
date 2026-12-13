# Dev67 known issues

**Internal testing only.** Confirm the [image checksum](dev67-handoff.md#verify-the-files) before testing. Record the ISO build separately from the installed package version. The fixes under review on GitHub are outside this image.

## What you may see

| Symptom | What to do |
| --- | --- |
| The installer cuts off the time zone selector after a display change. | Set the display size and scale **before** opening the installer. Starting at 800 × 600 and 125% showed the full German sidebar and scrollable pages. Shrinking an open window from 1280 × 800 at 100% can hide part of **Standort**. If still at the location step, close the wizard and reopen it at the intended size. [Reproduction](https://github.com/levkev/FluffyOS/issues/279) · [Retest plan](https://github.com/levkev/FluffyOS/issues/283) |
| Windows disappear briefly and the desktop returns in a software-rendered VM. | Save work before the test. Record the time, graphics adapter, renderer and VM accelerator. Check `coredumpctl list kwin_wayland` for a matching crash. Two crashes occurred with QEMU TCG, VirtIO VGA and llvmpipe. One preceded Bottles installation, so a crash during setup alone cannot establish the cause. [KWin investigation](https://github.com/levkev/FluffyOS/issues/288) |
| GPU usage reads unavailable. | Treat this as missing telemetry. A sleeping GPU and a GPU reporting zero activity are different cases. Record the GPU and driver with the report. [Hardware checks](https://github.com/levkev/FluffyOS/issues/55) |
| Idle CPU use is higher than expected. | Record the profile, visible widgets and display settings. The shipped desktop exceeded the added CPU target in the matched VM run. Keep results for reduced effects and gaming separate. [Measurements](https://github.com/levkev/FluffyOS/issues/305) |
| Typing immediately after opening Help does not filter topics. | Focus the search field first. In a direct launch with `fluffy-hub --page help`, six Tab presses reached search in the test session. Type **recovery** to find the three recovery topics. Focus order can change with the starting control. [Startup test](https://github.com/levkev/FluffyOS/issues/335) |
| A terminal date looks American with British regional settings. | Use `date +%F` for an unambiguous year-month-day value in test logs. With British time formatting, `date -d 2026-11-23 +%x` printed `11/23/26` on both stock Kubuntu and dev67. The same command with `+%F` printed `2026-11-23`. This observation applies to the terminal command. [Comparison](https://github.com/levkev/FluffyOS/issues/39#issuecomment-7662391776) |

## Recovery and test limits

If the desktop is unreadable, [restore a readable desktop](recovery.md#restore-a-readable-desktop). For a failed boot, [try the previous kernel](recovery.md#try-a-previously-installed-kernel). Before reinstalling, [back up files from the live image](recovery.md#inspect-and-back-up-files-from-the-live-image). The guided ext4 profile has no automatic snapshot rollback.

The [acceptance table](release-acceptance.md) identifies evidence from earlier builds. Physical GPU and controller tests, laptop suspend, [native performance](https://github.com/levkev/FluffyOS/issues/84), [signed-in Steam play](https://github.com/levkev/FluffyOS/issues/133) and [human screen-reader listening](https://github.com/levkev/FluffyOS/issues/107) remain open. Keep images and recordings internal while [distribution review](distribution-review.md) is pending.

When filing an issue, include the build, language, display size and scale, steps, expected behavior and observed result. For a VM, include its accelerator and graphics configuration. Remove credentials, personal paths and account details from logs and screenshots.
