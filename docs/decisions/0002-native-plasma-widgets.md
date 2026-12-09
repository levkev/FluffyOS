# 0002 Keep desktop navigation and status on the Plasma desktop layer

Fluffy Navigation and Fluffy Desktop Cards are separate native plasmoids. The bottom panel retains task management. Plasma puts the two plasmoids below ordinary windows and owns placement and sizing. The right widget stores visibility and order in its own configuration and only changes them when the user applies a choice.

Both the Hub and the widgets reuse the same desktop action implementation. It launches programs with explicit argument lists and calls KRunner and Plasma’s session prompt over the user session bus. The program does not perform the power operation itself.

The System card subscribes to KDE’s system-wide CPU usage and physical memory used percentage only while the card is visible. The Linux RAM provider reports total minus available memory divided by total physical memory. Each reading expires when updates stop for seven seconds. The current widget has no GPU subscription.

- [Plasma widget development](https://develop.kde.org/docs/plasma/widget/setup/)
- [KDE sensor API](https://api.kde.org/legacy/plasma/libksysguard/html/classKSysGuard_1_1Sensor.html)
- [KDE Linux memory provider](https://raw.githubusercontent.com/KDE/ksystemstats/Plasma/6.6/plugins/memory/linuxbackend.cpp)
