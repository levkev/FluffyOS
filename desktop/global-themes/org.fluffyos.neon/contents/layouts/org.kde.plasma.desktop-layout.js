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
const launchers = ["applications:org.kde.dolphin.desktop"];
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
    const area = screenGeometry(desktop.screen);
    const margin = Math.round(gridUnit * 1.35);
    const compact = area.width < 1400 || area.height < 850;
    const navigationWidth = compact ? 214 : 232;
    const navigationHeight = 350;
    const navigationTop = Math.max(64, Math.round((area.height - navigationHeight) / 2));
    desktop.addWidget("org.fluffyos.navigation", margin, navigationTop,
        navigationWidth, navigationHeight);

    if (area.width >= 1200 && area.height >= 700) {
        desktop.addWidget("org.fluffyos.identity", margin, navigationTop - 78,
            navigationWidth, 64);
    }

    if (area.width >= 1000 && area.height >= 700) {
        const cardsWidth = compact ? 270 : 310;
        const cardsTop = Math.round(gridUnit * 4.5);
        const cardsHeight = Math.min(552, area.height - cardsTop - Math.round(gridUnit * 4.5));
        desktop.addWidget("org.fluffyos.desktopcards", area.width - cardsWidth - margin,
            cardsTop, cardsWidth, cardsHeight);
    }
}
