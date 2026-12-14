(function (dockControl, request, layoutControl) {
    const focal = "org.fluffyos.focalimage";
    const readDesktop = () => desktopsForActivity(currentActivity()).find(desktop => desktop.screen === 0);
    const readCards = desktop => {
        const matches = desktop ? desktop.widgets().filter(widget => widget.type === "org.fluffyos.desktopcards") : [];
        return matches.length === 1 ? matches[0] : undefined;
    };
    const readWidget = widget => {
        widget.currentConfigGroup = ["General"];
        return {
            id: widget.id,
            order: String(widget.readConfig("order", "system,games,help")),
            system: String(widget.readConfig("showSystem", true)) !== "false",
            games: String(widget.readConfig("showGames", true)) !== "false",
            help: String(widget.readConfig("showHelp", true)) !== "false"
        };
    };
    const readWallpaper = desktop => {
        desktop.currentConfigGroup = ["Wallpaper", focal, "General"];
        const value = {
            id: desktop.id,
            activity: String(currentActivity()),
            plugin: desktop.wallpaperPlugin,
            image: String(desktop.readConfig("ImageUrl", "")),
            x: Number(desktop.readConfig("FocusX", 50)),
            y: Number(desktop.readConfig("FocusY", 50))
        };
        // Keep Fill implicit so older restore checkpoints still compare equal.
        const placement = String(desktop.readConfig("Placement", "fill"));
        if (placement !== "fill") value.placement = placement;
        return value;
    };
    const desktop = readDesktop();
    const cardWidget = readCards(desktop);
    const layout = layoutControl ? layoutControl(dockControl, desktop) : {};
    const snapshot = () => {
        const result = {};
        const dock = dockControl({});
        if (dock.status === "ok") {
            result.dock = dock.current;
        }
        if (cardWidget) {
            result.widgets = readWidget(cardWidget);
        }
        if (desktop) {
            result.wallpaper = readWallpaper(desktop);
        }
        const panels = layout.read ? layout.read() : undefined;
        if (panels) result.layout = panels;
        return result;
    };
    const equals = (a, b) => a === b || (a && b && typeof a === "object" && typeof b === "object"
        && Object.keys(a).length === Object.keys(b).length
        && Object.keys(a).every(key => Object.prototype.hasOwnProperty.call(b, key) && equals(a[key], b[key])));
    const matches = (values, expected) => Object.keys(expected).every(key => equals(values[key], expected[key]));

    const initial = snapshot();
    if (!request.expected) {
        return {status: "ok", values: initial};
    }
    if (!matches(initial, request.expected)) {
        return {status: "conflict", values: initial};
    }
    const stages = [];
    if (request.choice.widgets) {
        const widget = cardWidget;
        const apply = value => {
            widget.currentConfigGroup = ["General"];
            widget.writeConfig("order", value.order);
            widget.writeConfig("showSystem", value.system);
            widget.writeConfig("showGames", value.games);
            widget.writeConfig("showHelp", value.help);
            widget.reloadConfig();
        };
        stages.push({group: "widgets", apply});
    }
    if (request.choice.wallpaper) {
        const apply = value => {
            desktop.wallpaperPlugin = value.plugin;
            desktop.currentConfigGroup = ["Wallpaper", focal, "General"];
            desktop.writeConfig("ImageUrl", value.image);
            desktop.writeConfig("FocusX", value.x);
            desktop.writeConfig("FocusY", value.y);
            desktop.writeConfig("Placement", value.placement || "fill");
            desktop.reloadConfig();
        };
        stages.push({group: "wallpaper", apply});
    }
    if (request.choice.dock) {
        const apply = value => dockControl({expected: dockControl({}).current, choice: value});
        stages.push({group: "dock", apply});
    }
    if (request.choice.layout && layout.apply) {
        stages.push({group: "layout", apply: layout.apply});
    }
    const applied = [];
    for (const stage of stages) {
        applied.push(stage);
        stage.apply(request.choice[stage.group]);
        if (!equals(snapshot()[stage.group], request.choice[stage.group])) {
            for (const step of applied.reverse()) {
                step.apply(initial[step.group]);
            }
            const observed = snapshot();
            return {status: matches(observed, request.expected) ? "rejected" : "partial", values: observed};
        }
    }
    return {status: "ok", values: snapshot()};
})
