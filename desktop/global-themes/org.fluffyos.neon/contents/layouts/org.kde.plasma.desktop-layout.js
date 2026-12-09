const dock = new Panel;
dock.location = "bottom";
dock.alignment = "center";
dock.lengthMode = "fit";
dock.floating = true;
dock.height = Math.round(gridUnit * 3);

dock.addWidget("org.kde.plasma.kickoff");
const tasks = dock.addWidget("org.kde.plasma.icontasks");
tasks.currentConfigGroup = ["General"];
tasks.writeConfig("launchers", [
    "applications:org.fluffyos.Hub.desktop",
    "applications:org.kde.dolphin.desktop",
    "applications:systemsettings.desktop"
]);

const status = new Panel;
status.location = "top";
status.alignment = "right";
status.lengthMode = "fit";
status.floating = true;
status.height = Math.round(gridUnit * 2);

status.addWidget("org.kde.plasma.systemtray");
status.addWidget("org.kde.plasma.digitalclock");
