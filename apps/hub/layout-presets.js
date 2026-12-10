(function (dockControl, desktop) {
    const trayType = "org.kde.plasma.systemtray";
    const clockType = "org.kde.plasma.digitalclock";
    const pagerType = "org.kde.plasma.pager";
    const role = applet => {
        applet.currentConfigGroup = ["FluffyOS"];
        return String(applet.readConfig("role", ""));
    };
    const mark = (applet, value) => {
        applet.currentConfigGroup = ["FluffyOS"];
        applet.writeConfig("role", value);
    };
    const available = dockControl({});
    const dock = available.status === "ok" ? panelById(available.current.id) : undefined;
    if (!desktop || !dock || dock.screen !== desktop.screen) {
        return {};
    }
    const peers = panels().filter(panel => panel.id !== dock.id && panel.screen === desktop.screen);
    const marked = peers.filter(panel => role(panel) === "status");
    const candidates = marked.length ? marked : peers.filter(panel => {
        const types = panel.widgets().map(widget => widget.type);
        return panel.location === "top" && panel.lengthMode === "fit" && panel.alignment === "right"
            && types.length === 2 && types.includes(trayType) && types.includes(clockType);
    });
    if (candidates.length !== 1) {
        return {};
    }
    const status = candidates[0];
    const desktopTypes = {
        navigation: "org.fluffyos.navigation",
        identity: "org.fluffyos.identity",
        cards: "org.fluffyos.desktopcards"
    };

    const only = (items, test) => {
        const found = items.filter(test);
        return found.length === 1 ? found[0] : undefined;
    };
    const desktopWidget = key => only(desktop.widgets(), widget => widget.type === desktopTypes[key]);
    const panelState = panel => ({id: panel.id, edge: panel.location, alignment: panel.alignment,
        length: panel.lengthMode, floating: panel.floating, hiding: panel.hiding, size: panel.height,
        offset: panel.offset, custom: panel.lengthMode === "custom"
            ? {minimum: panel.minimumLength, maximum: panel.maximumLength} : null});
    const ownedPager = widget => widget.type === pagerType && role(widget) === "workspace-pager";
    const fixedWidgets = widgets => widgets.map(widget => widget.id).sort((first, second) => first - second);
    // Plasma destroys applets after the script returns. Suppress that transient instance in this script only.
    let removingPager = -1;
    const activeStatusWidgets = () => status.widgets().filter(widget => widget.id !== removingPager);

    function read() {
        const dockWidgets = dock.widgets();
        const statusWidgets = activeStatusWidgets();
        const tray = only(statusWidgets, widget => widget.type === trayType);
        const clock = only(statusWidgets, widget => widget.type === clockType);
        if (!tray || !clock || statusWidgets.filter(ownedPager).length > 1) {
            return undefined;
        }
        const widgets = {};
        for (const key of Object.keys(desktopTypes)) {
            const widget = desktopWidget(key);
            if (widget) {
                widget.currentConfigGroup = ["General"];
                widgets[key] = {id: widget.id, hidden: String(widget.readConfig("layoutHidden", false)) === "true"};
            }
        }
        return {
            id: desktop.id, activity: String(currentActivity()), screen: desktop.screen,
            dock: panelState(dock), status: panelState(status), widgets,
            dockWidgets: fixedWidgets(dockWidgets),
            statusWidgets: fixedWidgets(statusWidgets.filter(widget => !ownedPager(widget))),
            pager: statusWidgets.some(ownedPager),
            customPager: statusWidgets.some(widget => widget.type === pagerType && !ownedPager(widget)),
            grid: Math.round(gridUnit)
        };
    }

    function writePanel(panel, values) {
        if (panel.location !== values.edge) panel.location = values.edge;
        if (panel.lengthMode !== values.length) panel.lengthMode = values.length;
        if (panel.alignment !== values.alignment) panel.alignment = values.alignment;
        if (panel.floating !== values.floating) panel.floating = values.floating;
        if (panel.hiding !== values.hiding) panel.hiding = values.hiding;
        if (panel.height !== values.size) panel.height = values.size;
        if (values.custom) {
            if (panel.maximumLength < values.custom.minimum) panel.maximumLength = values.custom.maximum;
            if (panel.minimumLength !== values.custom.minimum) panel.minimumLength = values.custom.minimum;
            if (panel.maximumLength !== values.custom.maximum) panel.maximumLength = values.custom.maximum;
        }
        if (panel.offset !== values.offset) panel.offset = values.offset;
    }

    function apply(values) {
        mark(status, "status");
        writePanel(dock, values.dock);
        writePanel(status, values.status);

        const pager = activeStatusWidgets().find(ownedPager);
        if (pager && !values.pager) {
            removingPager = pager.id;
            pager.remove();
        } else if (!pager && values.pager && knownWidgetTypes.includes(pagerType)) {
            const added = status.addWidget(pagerType);
            if (added) mark(added, "workspace-pager");
        }
        for (const key of Object.keys(values.widgets)) {
            const widget = desktopWidget(key);
            if (widget && widget.id === values.widgets[key].id) {
                widget.currentConfigGroup = ["General"];
                widget.writeConfig("layoutHidden", values.widgets[key].hidden);
                widget.reloadConfig();
            }
        }
    }

    return {read, apply};
})
