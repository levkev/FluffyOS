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

if [ "${1:-}" = "--default-neon" ]; then
    theme=$(kreadconfig6 --file kdeglobals --group KDE --key LookAndFeelPackage)
    defaults=$(kreadconfig6 --file /usr/share/plasma/look-and-feel/org.fluffyos.neon/contents/defaults --group Wallpaper --key Image)
    layout_status=$(qdbus6 org.kde.plasmashell /PlasmaShell org.kde.PlasmaShell.evaluateScript '
        const desktop = desktopsForActivity(currentActivity()).find(item => item.screen === 0);
        desktop.currentConfigGroup = ["Wallpaper", "org.kde.image", "General"];
        const image = desktop.readConfig("Image", "");
        const identity = desktop.widgets().some(widget => widget.type === "org.fluffyos.identity");
        const dock = panels().some(panel => panel.location === "bottom"
            && panel.widgets().some(widget => widget.type === "org.kde.plasma.icontasks"));
        const status = panels().some(panel => {
            const widgets = panel.widgets().map(widget => widget.type);
            return panel.location === "top" && widgets.includes("org.kde.plasma.systemtray")
                && widgets.includes("org.kde.plasma.digitalclock");
        });
        print((image === "" || image.includes("FluffyNeonCity")) && identity && dock && status ? "present" : "missing");
    ')
    if [ "$theme" != "org.fluffyos.neon" ] || [ "$defaults" != "FluffyNeonCity" ] \
        || [ "$layout_status" != "present" ] \
        || [ ! -s /usr/share/wallpapers/FluffyNeonCity/contents/images/1672x941.png ] \
        || [ ! -s /usr/share/pixmaps/org.fluffyos.Hub.png ]; then
        printf '%s\n' 'The default Fluffy Neon wallpaper, identity, dock or status panel is missing.' >&2
        exit 1
    fi
fi

for section in home games tools settings help couch; do
    QT_QPA_PLATFORM=wayland fluffy-hub --page "$section" --smoke-test
done

if QT_QPA_PLATFORM=wayland fluffy-hub --page unsupported --smoke-test; then
    printf '%s\n' 'The Hub accepted an unknown navigation route.' >&2
    exit 1
fi
