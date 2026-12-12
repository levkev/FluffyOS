import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.plasmoid
import FluffyOS.Desktop 1.0

PlasmoidItem {
    id: root
    Plasmoid.backgroundHints: PlasmaCore.Types.NoBackground

    readonly property bool layoutHidden: String(Plasmoid.configuration.layoutHidden) === "true"
    readonly property bool showSystem: String(Plasmoid.configuration.showSystem) !== "false"
    readonly property bool showGames: String(Plasmoid.configuration.showGames) !== "false"
    readonly property bool showHelp: String(Plasmoid.configuration.showHelp) !== "false"
    readonly property bool metricsPaused: gamingClient.state.effective === true
    readonly property bool sampleMetrics: visible && !layoutHidden && showSystem && ScreenLockState.unlocked && !metricsPaused
    readonly property var cardOrder: {
        const defaults = ["system", "games", "help"];
        const stored = (Plasmoid.configuration.order || "").split(",");
        return stored.length === defaults.length && defaults.every(key => stored.includes(key))
            ? stored : defaults;
    }

    implicitWidth: 304
    implicitHeight: cards.implicitHeight

    // Plasma 6.6 can leave a saved applet beyond the grid when a panel changes the work area.
    // Ask the native grid to place the saved geometry again without overwriting it.
    readonly property var appletContainer: parent?.contentItem === root ? parent : null
    readonly property var desktopLayout: typeof appletContainer?.parent?.restoreItem === "function"
        ? appletContainer.parent : null
    readonly property bool editingGrid: desktopLayout?.editMode === true || appletContainer?.editMode === true
    readonly property bool canUseGrid: desktopLayout !== null && !layoutHidden
        && !editingGrid && !desktopLayout.relayoutLock
    // Remember how much work area the saved placement needs until the panel is undone.
    property size restoreWhenGridFits: Qt.size(0, 0)
    readonly property bool needsGridRestore: {
        const item = appletContainer;
        const grid = desktopLayout;
        if (!canUseGrid || item.width <= 0 || item.height <= 0
                || item.width > grid.width || item.height > grid.height) {
            return false;
        }
        return item.x < -1 || item.y < -1
            || item.x + item.width > grid.width + 1 || item.y + item.height > grid.height + 1;
    }
    onNeedsGridRestoreChanged: {
        if (needsGridRestore) {
            gridRestore.restart();
        }
    }
    readonly property bool canReturnToStoredPosition: canUseGrid && restoreWhenGridFits.width > 0
        && desktopLayout.width >= restoreWhenGridFits.width
        && desktopLayout.height >= restoreWhenGridFits.height
    onCanReturnToStoredPositionChanged: {
        if (canReturnToStoredPosition) {
            gridRestore.restart();
        }
    }
    onDesktopLayoutChanged: restoreWhenGridFits = Qt.size(0, 0)
    onEditingGridChanged: {
        if (editingGrid) {
            restoreWhenGridFits = Qt.size(0, 0);
        }
    }

    Timer {
        id: gridRestore
        interval: 250
        onTriggered: {
            if (!root.canReturnToStoredPosition && !root.needsGridRestore) {
                return;
            }
            const item = root.appletContainer;
            const grid = root.desktopLayout;
            if (root.canReturnToStoredPosition) {
                root.restoreWhenGridFits = Qt.size(0, 0);
            } else if (root.restoreWhenGridFits.width === 0
                       && (item.x + item.width > grid.width + 1 || item.y + item.height > grid.height + 1)) {
                root.restoreWhenGridFits = Qt.size(Math.max(item.width, item.x + item.width),
                                                   Math.max(item.height, item.y + item.height));
            }
            grid.restoreItem(item);
        }
    }

    DesktopServices { id: services }
    GamingClient { id: gamingClient }
    AppearanceSettings { id: settings }
    DensityMetrics {
        id: metrics
        density: settings.effective.density
    }

    PercentSensor {
        id: cpu
        enabled: root.sampleMetrics
        sensorId: "cpu/all/usage"
    }

    PercentSensor {
        id: ram
        enabled: root.sampleMetrics
        sensorId: "memory/physical/usedPercent"
    }

    WidgetViewport {
        id: viewport
        visible: !root.layoutHidden
        anchors.fill: parent
        keyboardScrolling: true
        contentHeight: cards.implicitHeight

        ColumnLayout {
            id: cards
            width: viewport.viewportWidth
            spacing: metrics.largeSpacing

            Repeater {
                model: root.cardOrder
                delegate: Loader {
                    required property string modelData
                    Layout.fillWidth: true
                    active: !root.layoutHidden && ({system: root.showSystem, games: root.showGames, help: root.showHelp})[modelData]
                    visible: active
                    Layout.preferredHeight: item ? item.implicitHeight : 0
                    sourceComponent: ({system: systemComponent, games: gamesComponent, help: helpComponent})[modelData]
                }
            }

            Controls.Label {
                visible: services.error !== ""
                text: services.error
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
            }
        }
    }

    Component {
        id: systemComponent
        Item {
            Layout.fillWidth: true
            implicitHeight: systemCard.implicitHeight + 2 * metrics.largeSpacing

            CardSurface {
                id: systemSurface
                appearance: settings
                anchors.fill: parent
                accent: settings.effective.primary
                choice: settings.effective
            }

            ColumnLayout {
                id: systemCard
                anchors.fill: parent
                anchors.margins: metrics.largeSpacing
                spacing: metrics.smallSpacing

                Kirigami.Heading {
                    text: qsTr("System")
                    level: 3
                    color: systemSurface.textStyle.foreground
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: metrics.smallSpacing
                    Metric {
                        Layout.fillWidth: true
                        title: qsTr("CPU")
                        textColor: systemSurface.textStyle.foreground
                        accent: settings.effective.primary
                        percent: cpu.reading
                        paused: root.metricsPaused
                    }
                    Metric {
                        Layout.fillWidth: true
                        title: qsTr("GPU")
                        textColor: systemSurface.textStyle.foreground
                    }
                    Metric {
                        Layout.fillWidth: true
                        title: qsTr("RAM")
                        textColor: systemSurface.textStyle.foreground
                        accent: settings.effective.secondary
                        percent: ram.reading
                        paused: root.metricsPaused
                    }
                }

                Controls.Label {
                    Layout.fillWidth: true
                    color: systemSurface.textStyle.foreground
                    text: root.metricsPaused
                        ? qsTr("CPU and RAM updates paused during Gaming Mode. GPU unavailable.")
                        : qsTr("System-wide CPU, updated about every 2 s. RAM is used out of total physical memory. GPU unavailable.")
                    wrapMode: Text.WordWrap
                }
                GamingModeControl {
                    Layout.fillWidth: true
                    textColor: systemSurface.textStyle.foreground
                    gaming: gamingClient
                }
                Controls.Button {
                    Layout.minimumHeight: metrics.rowHeight
                    text: qsTr("System Monitor")
                    onClicked: services.activate("monitor")
                }
            }
        }
    }

    Component {
        id: gamesComponent
        Item {
            Layout.fillWidth: true
            implicitHeight: gamesCard.implicitHeight + 2 * metrics.largeSpacing

            CardSurface {
                id: gamesSurface
                appearance: settings
                anchors.fill: parent
                accent: settings.effective.secondary
                choice: settings.effective
            }

            ColumnLayout {
                id: gamesCard
                anchors.fill: parent
                anchors.margins: metrics.largeSpacing
                spacing: metrics.smallSpacing

                Kirigami.Heading {
                    color: gamesSurface.textStyle.foreground
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    text: qsTr("Game Library")
                    level: 3
                }
                GameLibraryView {
                    Layout.fillWidth: true
                    textColor: gamesSurface.textStyle.foreground
                    compact: true
                    density: metrics.density
                    library: LibraryClient {}
                }
                Flow {
                    Layout.fillWidth: true
                    spacing: metrics.smallSpacing
                    Controls.Button {
                        height: Math.max(implicitHeight, metrics.rowHeight)
                        text: qsTr("Open library")
                        onClicked: services.activate("library")
                    }
                    Controls.Button {
                        height: Math.max(implicitHeight, metrics.rowHeight)
                        text: qsTr("Couch mode")
                        onClicked: services.activate("couch")
                    }
                }
            }
        }
    }

    Component {
        id: helpComponent
        Item {
            Layout.fillWidth: true
            implicitHeight: helpCard.implicitHeight + 2 * metrics.largeSpacing

            CardSurface {
                id: helpSurface
                appearance: settings
                anchors.fill: parent
                accent: settings.effective.tertiary
                choice: settings.effective
            }

            ColumnLayout {
                id: helpCard
                anchors.fill: parent
                anchors.margins: metrics.largeSpacing
                spacing: metrics.smallSpacing

                Kirigami.Heading {
                    color: helpSurface.textStyle.foreground
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    visible: settings.effective.presence !== "subtle"
                    text: qsTr("Fluffy Assistant")
                    level: 3
                }
                Controls.Button {
                    Layout.minimumHeight: metrics.rowHeight
                    text: qsTr("Desktop help")
                    onClicked: services.activate("help")
                }
            }
        }
    }
}
