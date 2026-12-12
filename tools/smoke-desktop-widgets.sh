#!/bin/sh
set -eu

widget_status=$(qdbus6 org.kde.plasmashell /PlasmaShell org.kde.PlasmaShell.evaluateScript '
    const widgets = [];
    for (const desktop of desktops()) {
        for (const widget of desktop.widgets()) {
            widgets.push(widget.type);
        }
    }
    print(widgets.includes("org.fluffyos.navigation") && widgets.includes("org.fluffyos.desktopcards")
        ? "present" : "missing");
')
if [ "$widget_status" != "present" ]; then
    printf '%s\n' 'Apply the Fluffy Neon layout in a disposable Plasma session before running this check.' >&2
    exit 1
fi

mode=
case "${1:-}" in
    --default-neon) mode=stock ;;
    --composition-bounds) mode=bounds ;;
    --composition-sides) mode=sides ;;
    --compact-startup) mode=compact ;;
    --card-geometry) mode=geometry ;;
    --live-shortcuts) mode=live-shortcuts ;;
esac
if [ -n "$mode" ]; then
    layout_status=$(qdbus6 org.kde.plasmashell /PlasmaShell org.kde.PlasmaShell.evaluateScript '
        function checkLayout(mode) {
            const activeDesktops = desktopsForActivity(currentActivity()).filter(item => item.screen >= 0);
            const desktop = activeDesktops.find(item => item.screen === 0);
            if (!desktop) {
                return "primary desktop missing";
            }
            desktop.currentConfigGroup = ["Wallpaper", "org.kde.image", "General"];
            const image = desktop.readConfig("Image", "");
            if (mode === "stock" && image !== "" && !image.includes("FluffyNeonCity")) {
                return "default wallpaper missing";
            }
            const composition = ["org.fluffyos.identity", "org.fluffyos.navigation", "org.fluffyos.desktopcards"];
            const expectedWidgets = mode === "compact" ? composition.slice(1) : composition;
            const area = screenGeometry(desktop.screen);
            const primaryWidgets = desktop.widgets().filter(widget => composition.includes(widget.type));
            const bounds = primaryWidgets.map(widget => widget.geometry);
            if (primaryWidgets.length !== expectedWidgets.length
                || !expectedWidgets.every(type => primaryWidgets.some(widget => widget.type === type))
                || !bounds.every(rect => rect.width > 0 && rect.height > 0
                    && rect.x >= 0 && rect.y >= 0
                    && rect.x + rect.width <= area.width && rect.y + rect.height <= area.height)) {
                return "primary desktop widgets missing or outside the display";
            }
            const overlap = bounds.some((first, index) => bounds.slice(index + 1).some(second =>
                first.x < second.x + second.width && second.x < first.x + first.width
                && first.y < second.y + second.height && second.y < first.y + first.height));
            if (overlap) {
                return "primary desktop widgets overlap";
            }
            if (activeDesktops.some(item => item.screen !== desktop.screen
                && item.widgets().some(widget => composition.includes(widget.type)))) {
                return "a secondary desktop contains part of the default FluffyOS composition";
            }
            if (mode === "geometry") {
                const cards = primaryWidgets.find(widget => widget.type === "org.fluffyos.desktopcards");
                const rect = cards.geometry;
                return "geometry " + [rect.x, rect.y, rect.width, rect.height].join(" ");
            }
            if (mode === "bounds") {
                return "present";
            }
            if (mode === "compact" && area.height < 700 && bounds.some(rect =>
                rect.y < 2 * gridUnit || rect.y + rect.height > area.height - 3 * gridUnit)) {
                return "compact widgets intrude on the top status panel or dock";
            }
            if (mode === "sides" || mode === "compact") {
                const nav = primaryWidgets.find(widget => widget.type === "org.fluffyos.navigation").geometry;
                const cards = primaryWidgets.find(widget => widget.type === "org.fluffyos.desktopcards").geometry;
                return nav.x + nav.width <= area.width / 2 && cards.x >= area.width / 2
                    ? "present" : "default navigation or cards on the wrong side";
            }
            const primaryPanels = panels().filter(panel => panel.screen === desktop.screen);
            const dock = primaryPanels.find(panel => panel.location === "bottom"
                && panel.widgets().some(widget => widget.type === "org.kde.plasma.icontasks"));
            const status = primaryPanels.some(panel => {
                const widgets = panel.widgets().map(widget => widget.type);
                return panel.location === "top" && widgets.includes("org.kde.plasma.systemtray")
                    && widgets.includes("org.kde.plasma.digitalclock");
            });
            if (!dock || !status) {
                return "dock or status panel missing from the primary display";
            }
            const dockTasks = dock.widgets().find(widget => widget.type === "org.kde.plasma.icontasks");
            dockTasks.currentConfigGroup = ["General"];
            const launchers = String(dockTasks.readConfig("launchers", "")).split(",");
            if (mode === "live-shortcuts") {
                desktop.currentConfigGroup = ["General"];
                const hidden = String(desktop.readConfig("filterPattern", "")).split(" ");
                return applicationExists("kubuntu-calamares.desktop")
                    && launchers.includes("applications:kubuntu-calamares.desktop")
                    && Number(desktop.readConfig("filterMode", 0)) === 2
                    && ["kubuntu-calamares.desktop", "org.kfocus.web.howtos.desktop",
                        "org.kubuntu.web.home.desktop"].every(name => hidden.includes(name))
                    ? "present" : "live installer pin or shortcut filter missing";
            }
            const steam = ["steam.desktop", "com.valvesoftware.Steam.desktop"].find(id => applicationExists(id));
            const expected = ["applications:org.kde.dolphin.desktop", "applications:org.fluffyos.Hub.desktop"];
            if (defaultApplication("browser")) {
                expected.push("preferred://browser");
            }
            if (steam) {
                expected.push("applications:" + steam);
            }
            return expected.every(launcher => launchers.includes(launcher))
                ? "present" : "default dock pins missing";
        }
        print(checkLayout("'"$mode"'"));
    ')
    if [ "$mode" = geometry ]; then
        case "$layout_status" in
            'geometry '*) printf '%s\n' "${layout_status#geometry }"; exit 0 ;;
        esac
    fi
    if [ "$layout_status" != "present" ]; then
        printf 'The FluffyOS desktop composition did not pass inspection (%s).\n' "$layout_status" >&2
        exit 1
    fi
    if [ "$mode" = stock ]; then
        theme=$(kreadconfig6 --file kdeglobals --group KDE --key LookAndFeelPackage)
        defaults=$(kreadconfig6 --file /usr/share/plasma/look-and-feel/org.fluffyos.neon/contents/defaults --group Wallpaper --key Image)
        if [ "$theme" != "org.fluffyos.neon" ] || [ "$defaults" != "FluffyNeonCity" ] \
            || [ ! -s /usr/share/wallpapers/FluffyNeonCity/contents/images/1672x941.png ] \
            || [ ! -s /usr/share/pixmaps/org.fluffyos.Hub.png ]; then
            printf '%s\n' 'The default Fluffy Neon theme did not pass inspection.' >&2
            exit 1
        fi
    fi
fi

for section in home games tools settings help couch setup; do
    QT_QPA_PLATFORM=wayland fluffy-hub --page "$section" --smoke-test
done

if QT_QPA_PLATFORM=wayland fluffy-hub --page unsupported --smoke-test; then
    printf '%s\n' 'The Hub accepted an unknown navigation route.' >&2
    exit 1
fi
