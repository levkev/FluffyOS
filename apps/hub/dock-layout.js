(function (request) {
    const panelsOnDesktop = panels();
    const marked = panelsOnDesktop.filter(panel => {
        panel.currentConfigGroup = ["FluffyOS"];
        return panel.readConfig("role", "") === "dock";
    });
    // Older Fluffy Neon installs identify their dock by the Fluffy Hub pin.
    const candidates = marked.length ? marked : panelsOnDesktop.filter(panel =>
        panel.widgets().some(widget => {
            if (widget.type !== "org.kde.plasma.icontasks") {
                return false;
            }
            widget.currentConfigGroup = ["General"];
            const launchers = String(widget.readConfig("launchers", "")).split(",");
            return launchers.includes("applications:org.fluffyos.Hub.desktop");
        })
    );
    if (candidates.length !== 1) {
        return {status: candidates.length ? "ambiguous" : "missing"};
    }
    const dock = candidates[0];
    if (dock.screen < 0 || dock.height <= 0) {
        return {status: "unavailable"};
    }
    const current = () => ({id: dock.id, edge: dock.location, size: dock.height});
    let status = "ok";
    if (request.expected) {
        const before = current();
        const expected = request.expected;
        const requested = request.choice;
        if (before.id !== expected.id || before.edge !== expected.edge || before.size !== expected.size) {
            status = "conflict";
        } else {
            dock.location = requested.edge;
            dock.height = requested.size;
            const observed = current();
            if (observed.edge !== requested.edge || observed.size !== requested.size) {
                dock.location = before.edge;
                dock.height = before.size;
                status = "rejected";
            } else {
                dock.currentConfigGroup = ["FluffyOS"];
                dock.writeConfig("role", "dock");
            }
        }
    }
    return {status, current: current(), defaultSize: Math.round(gridUnit * 3)};
})
