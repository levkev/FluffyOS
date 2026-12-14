import QtCore
import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Kirigami.ApplicationWindow {
    id: window

    required property string baseName
    required property string architecture
    required property string qtVersion
    required property string displayPlatform
    required property string initialSection
    required property var desktopActions
    required property var appearance
    required property var profiles
    required property var dockLayout
    required property var motion
    required property var gaming
    required property var library
    required property bool openLibrary
    required property var readiness
    required property var guide
    property bool showingSetup: initialSection === "setup"

    title: qsTr("Fluffy Hub")
    width: 700
    height: 460
    visible: true

    Settings {
        id: setupSettings
        category: "FirstRun"
        property bool dismissed: false
    }

    function dismissSetup() {
        setupSettings.dismissed = true;
        setupSettings.sync();
    }

    LayoutEditor {
        id: setupLayout
        appearance: window.appearance
        profiles: window.profiles
        onCouchRequested: couchDialog.open()
    }

    ProfileEditor {
        id: setupProfiles
        appearance: window.appearance
        profiles: window.profiles
    }

    DensityMetrics {
        id: metrics
        density: window.appearance.effective.density
    }
    onClosing: close => {
        if (desktopActions.installingLauncher) {
            close.accepted = false;
            desktopActions.cancelLauncherInstall();
        } else if (dockLayout.pending || dockLayout.busy || profiles.pending) {
            close.accepted = false;
        }
    }

    Component.onCompleted: {
        if (initialSection === "couch") {
            couchDialog.open();
        } else if (openLibrary) {
            libraryDialog.open();
        }
    }

    CouchDialog {
        id: couchDialog
        desktopActions: window.desktopActions
        density: metrics.density
    }

    Controls.Dialog {
        id: readinessDialog
        title: qsTr("Gaming readiness")
        parent: Controls.Overlay.overlay
        anchors.centerIn: parent
        width: Math.min(window.width - 32, 610)
        height: Math.min(window.height - 32, 430)
        modal: true
        padding: 16
        standardButtons: Controls.Dialog.Close
        contentItem: WidgetViewport {
            id: readinessScroll
            contentHeight: readinessContent.implicitHeight
            keyboardScrolling: true
            Accessible.role: Accessible.Pane
            Accessible.name: readinessDialog.title
            ColumnLayout {
                id: readinessContent
                width: readinessScroll.viewportWidth
                Controls.Label {
                    visible: window.readiness.checking
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    text: qsTr("Checking graphics and system information…")
                }
                Repeater {
                    model: window.readiness.rows
                    RowLayout {
                        required property var modelData
                        Layout.fillWidth: true
                        Controls.Label {
                            Layout.preferredWidth: Math.min(190, readinessScroll.viewportWidth * 0.42)
                            wrapMode: Text.WordWrap
                            text: parent.modelData.name
                        }
                        Controls.Label {
                            Layout.fillWidth: true
                            wrapMode: Text.WordWrap
                            text: parent.modelData.value
                        }
                    }
                }
                Controls.Button {
                    text: qsTr("Refresh")
                    enabled: !window.readiness.checking
                    onClicked: window.readiness.refresh()
                }
            }
        }
    }

    Controls.Dialog {
        id: libraryDialog
        title: qsTr("Game Library")
        parent: Controls.Overlay.overlay
        anchors.centerIn: parent
        width: Math.min(window.width - 32, 650)
        height: Math.min(window.height - 32, 430)
        modal: true
        padding: 16
        standardButtons: Controls.Dialog.Close
        contentItem: WidgetViewport {
            id: libraryScroll
            contentHeight: libraryContent.implicitHeight
            GameLibraryView {
                id: libraryContent
                width: libraryScroll.viewportWidth
                library: window.library
                density: metrics.density
            }
        }
    }

    pageStack.initialPage: Kirigami.Page {
        title: qsTr("Fluffy Hub")

        ColumnLayout {
            anchors.fill: parent
            spacing: metrics.smallSpacing

            Controls.TabBar {
                id: tabs
                visible: !window.showingSetup
                background: CardSurface {
                    appearance: window.appearance
                    accent: window.appearance.effective.primary
                    choice: window.appearance.effective
                }
                Layout.fillWidth: true
                currentIndex: ["home", "games", "tools", "settings", "help"]
                    .indexOf(window.initialSection === "couch" ? "games"
                             : window.initialSection === "setup" ? "home" : window.initialSection)

                Controls.TabButton { text: qsTr("Home") }
                Controls.TabButton { text: qsTr("Games") }
                Controls.TabButton { text: qsTr("Tools") }
                Controls.TabButton { text: qsTr("Personalise") }
                Controls.TabButton { text: qsTr("Help") }
            }


            AccentGradient {
                Layout.fillWidth: true
                Layout.preferredHeight: 4
                radius: 1
                choice: window.appearance.effective
            }
            Loader {
                Layout.fillWidth: true
                Layout.fillHeight: true
                sourceComponent: window.showingSetup ? setup : [home, games, tools, settings, help][tabs.currentIndex]
            }

            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: desktopActions.error
                visible: text !== ""
            }
        }
    }

    Component {
        id: setup
        SetupPage {
            appearance: window.appearance
            desktopActions: window.desktopActions
            readiness: window.readiness
            rowHeight: metrics.rowHeight
            onDone: {
                window.dismissSetup();
                tabs.currentIndex = 0;
                window.showingSetup = false;
            }
            onLayoutRequested: setupLayout.open()
            onPresetsRequested: setupProfiles.open()
            onReadinessRequested: readinessDialog.open()
            onCouchRequested: couchDialog.open()
            onHubPageRequested: index => {
                tabs.currentIndex = index;
                window.showingSetup = false;
            }
        }
    }

    Component {
        id: home
        Kirigami.FormLayout {
            Controls.Button {
                visible: !setupSettings.dismissed
                text: qsTr("Continue setup")
                icon.name: "org.fluffyos.Hub"
                onClicked: window.showingSetup = true
            }
            Controls.Button {
                visible: !setupSettings.dismissed
                text: qsTr("Skip setup")
                onClicked: window.dismissSetup()
            }
            Controls.Label {
                Kirigami.FormData.label: qsTr("Operating system")
                text: window.baseName
            }
            Controls.Label {
                Kirigami.FormData.label: qsTr("Architecture")
                text: window.architecture
            }
            Controls.Label {
                Kirigami.FormData.label: qsTr("Qt version")
                text: window.qtVersion
            }
            Controls.Label {
                Kirigami.FormData.label: qsTr("Qt display backend")
                text: window.displayPlatform
            }
        }
    }

    Component {
        id: games
        WidgetViewport {
            id: gameScroll
            contentHeight: gamingOptions.implicitHeight
            ColumnLayout {
                id: gamingOptions
                width: gameScroll.viewportWidth
                spacing: metrics.largeSpacing
                Component.onCompleted: desktopActions.refreshLaunchers()
                Kirigami.Heading {
                    Layout.fillWidth: true
                    text: qsTr("Gaming and Windows apps")
                    wrapMode: Text.WordWrap
                    level: 2
                }
                Flow {
                    Layout.fillWidth: true
                    spacing: metrics.smallSpacing
                    Controls.Button {
                        height: Math.max(implicitHeight, metrics.rowHeight)
                        text: qsTr("Game Library")
                        onClicked: libraryDialog.open()
                    }
                    Controls.Button {
                        height: Math.max(implicitHeight, metrics.rowHeight)
                        text: qsTr("Gaming readiness")
                        onClicked: {
                            window.readiness.refresh()
                            readinessDialog.open()
                        }
                    }
                }
                GamingModeControl {
                    Layout.fillWidth: true
                    gaming: window.gaming
                }

                Controls.Button {
                    Layout.minimumHeight: metrics.rowHeight
                    text: qsTr("Couch mode")
                    icon.name: "applications-games"
                    onClicked: couchDialog.open()
                }

                Controls.Label {
                    Layout.fillWidth: true
                    visible: text.length > 0
                    wrapMode: Text.Wrap
                    text: desktopActions.launcherInstallStatus
                }
                Controls.Label {
                    Layout.fillWidth: true
                    visible: text.length > 0
                    wrapMode: Text.WrapAnywhere
                    textFormat: Text.PlainText
                    text: desktopActions.launcherInstallDetails
                }
                Controls.Button {
                    visible: desktopActions.installingLauncher
                    text: qsTr("Cancel installation")
                    onClicked: desktopActions.cancelLauncherInstall()
                }
                Repeater {
                    model: [
                        { title: qsTr("Steam"), route: "steam" },
                        { title: qsTr("Heroic"), route: "heroic" },
                        { title: qsTr("Bottles"), route: "bottles" }
                    ]

                    RowLayout {
                        required property var modelData
                        readonly property bool nativeLauncher: modelData.route === "steam"
                        readonly property bool checking: !nativeLauncher && desktopActions.inspectingLaunchers
                        readonly property bool statusKnown: nativeLauncher || desktopActions.flatpakStatusKnown
                        readonly property bool installed: nativeLauncher ? desktopActions.steamInstalled
                            : statusKnown && desktopActions.flatpakLauncherInstalled(modelData.route)
                        Layout.fillWidth: true

                        Controls.Label {
                            Layout.fillWidth: true
                            text: parent.modelData.title
                        }
                        Controls.Label {
                            text: parent.checking ? qsTr("Checking…")
                                : !parent.statusKnown ? qsTr("Status unavailable")
                                : parent.installed ? qsTr("Installed") : qsTr("Setup needed")
                        }
                        Controls.Button {
                            Layout.minimumHeight: metrics.rowHeight
                            text: (parent.nativeLauncher || parent.installed ? qsTr("Open %1")
                                : qsTr("Install %1")).arg(parent.modelData.title)
                            enabled: parent.installed || (!parent.nativeLauncher && !parent.checking
                                && !desktopActions.installingLauncher)
                            onClicked: {
                                if (parent.installed)
                                    desktopActions.activate(parent.modelData.route);
                                else
                                    desktopActions.installLauncher(parent.modelData.route);
                            }
                        }
                    }
                }
                Controls.Label {
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                    text: qsTr("Install Heroic and Bottles system-wide from Flathub. Setup requires internet access and may ask for an administrator password.")
                }
                Controls.Button {
                    text: qsTr("Refresh launcher status")
                    enabled: !desktopActions.inspectingLaunchers
                    onClicked: desktopActions.refreshLaunchers()
                }
                Controls.Button {
                    text: qsTr("Browse applications in Discover")
                    onClicked: desktopActions.activate("discover")
                }
                Controls.Button {
                    text: qsTr("Windows applications in Fluffy Bridge")
                    onClicked: desktopActions.activate("bridge")
                }
            }
        }
    }

    Component {
        id: tools
        ColumnLayout {
            spacing: metrics.largeSpacing
            Kirigami.Heading { text: qsTr("Fluffy Tools"); level: 2 }
            Controls.Button {
                Layout.minimumHeight: metrics.rowHeight
                text: qsTr("Desktop setup")
                onClicked: window.showingSetup = true
            }
            Controls.Button {
                Layout.minimumHeight: metrics.rowHeight
                text: qsTr("System Monitor")
                onClicked: desktopActions.activate("monitor")
            }
            Controls.Button {
                Layout.minimumHeight: metrics.rowHeight
                text: qsTr("Search installed applications")
                onClicked: desktopActions.activate("apps")
            }
            Item { Layout.fillHeight: true }
        }
    }

    Component {
        id: settings
        Personalise {
            appearance: window.appearance
            profiles: window.profiles
            dockLayout: window.dockLayout
            motion: window.motion
            desktopActions: window.desktopActions
            onCouchRequested: couchDialog.open()
        }
    }

    Component {
        id: help
        HelpPage {
            baseName: window.baseName
            guide: window.guide
            desktopActions: window.desktopActions
            onGamesRequested: tabs.currentIndex = 1
        }
    }
}
