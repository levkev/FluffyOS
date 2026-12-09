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

for section in home games tools settings help; do
    QT_QPA_PLATFORM=wayland fluffy-hub --page "$section" --smoke-test
done

if QT_QPA_PLATFORM=wayland fluffy-hub --page unsupported --smoke-test; then
    printf '%s\n' 'The Hub accepted an unknown navigation route.' >&2
    exit 1
fi
