const dock = new Panel;
dock.location = "bottom";
dock.alignment = "center";
dock.lengthMode = "fit";
dock.floating = true;
dock.height = Math.round(gridUnit * 3);
dock.currentConfigGroup = ["FluffyOS"];
dock.writeConfig("role", "dock");

dock.addWidget("org.kde.plasma.kickoff");
const tasks = dock.addWidget("org.kde.plasma.icontasks");
tasks.currentConfigGroup = ["General"];
const liveInstaller = "kubuntu-calamares.desktop";
const liveSession = applicationExists(liveInstaller);
const launchers = ["applications:org.kde.dolphin.desktop"];
if (liveSession) {
    launchers.push("applications:" + liveInstaller);
}
if (defaultApplication("browser")) {
    launchers.push("preferred://browser");
}
const steam = ["steam.desktop", "com.valvesoftware.Steam.desktop"].find(id => applicationExists(id));
if (steam) {
    launchers.push("applications:" + steam);
}
launchers.push("applications:org.fluffyos.Hub.desktop");
tasks.writeConfig("launchers", launchers.join(","));

const status = new Panel;
status.location = "top";
status.alignment = "right";
status.lengthMode = "fit";
status.floating = true;
status.height = Math.round(gridUnit * 2);
status.currentConfigGroup = ["FluffyOS"];
status.writeConfig("role", "status");

status.addWidget("org.kde.plasma.systemtray");
status.addWidget("org.kde.plasma.digitalclock");

// Place desktop widgets only on the primary Plasma screen, leaving secondary displays clear.
const desktop = desktopsForActivity(currentActivity()).find(item => item.screen === 0);
if (desktop) {
    if (liveSession) {
        desktop.currentConfigGroup = ["General"];
        if (Number(desktop.readConfig("filterMode", 0)) === 0) {
            // Keep the live shortcut files in Desktop without drawing them beneath the widgets.
            desktop.writeConfig("filterPattern",
                [liveInstaller, "org.kfocus.web.howtos.desktop", "org.kubuntu.web.home.desktop"].join(" "));
            desktop.writeConfig("filterMode", 2);
        }
    }
    const area = screenGeometry(desktop.screen);
    const margin = Math.round(gridUnit * 1.35);
    const compact = area.width < 1400 || area.height < 850;
    const smallWorkArea = area.width < 1000 || area.height < 700;
    const cardsTop = Math.round(gridUnit * 4.5);
    const availableHeight = Math.max(1, area.height - 2 * cardsTop);
    const navigationWidth = compact ? Math.min(214, Math.floor(area.width * 0.35)) : 232;
    // Leave room for the grid to place navigation below the desktop icons.
    const compactNavigationHeight = Math.max(gridUnit * 4, availableHeight - gridUnit * 3);
    const navigationHeight = smallWorkArea ? Math.min(350, compactNavigationHeight) : 350;
    const navigationTop = smallWorkArea ? cardsTop : Math.max(64, Math.round((area.height - navigationHeight) / 2));
    desktop.addWidget("org.fluffyos.navigation", margin, navigationTop,
        navigationWidth, navigationHeight);

    if (area.width >= 1200 && area.height >= 700) {
        desktop.addWidget("org.fluffyos.identity", margin, navigationTop - 78,
            navigationWidth, 64);
    }

    const wantedCardsWidth = compact ? 270 : 310;
    const cardsWidth = Math.min(wantedCardsWidth, area.width - navigationWidth - 3 * margin);
    if (cardsWidth >= 224 && availableHeight >= gridUnit * 4) {
        const cardsHeight = Math.min(552, availableHeight);
        desktop.addWidget("org.fluffyos.desktopcards", area.width - cardsWidth - margin,
            cardsTop, cardsWidth, cardsHeight);
    }
}
