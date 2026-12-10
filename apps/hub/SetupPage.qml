import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

ColumnLayout {
    id: setup

    required property var appearance
    required property var desktopActions
    required property var readiness
    required property real rowHeight

    signal done()
    signal layoutRequested()
    signal presetsRequested()
    signal readinessRequested()
    signal couchRequested()
    signal hubPageRequested(int index)

    function refresh() {
        desktopActions.refreshLaunchers();
        readiness.refresh();
    }

    function connectionDescription() {
        if (readiness.checking)
            return qsTr("Checking network and graphics…");
        switch (readiness.connectivity) {
        case "full":
            return qsTr("NetworkManager reports internet access.");
        case "none":
            return qsTr("Offline. Download Steam, Heroic and optional tools when you reconnect.");
        case "limited":
        case "portal":
            return qsTr("The connection has limited access. Connect to the internet before downloading.");
        default:
            return qsTr("Internet access could not be checked. The desktop and offline guide are ready to use.");
        }
    }

    Component.onCompleted: refresh()
    spacing: Kirigami.Units.smallSpacing

    RowLayout {
        Layout.fillWidth: true
        Kirigami.Icon {
            source: "org.fluffyos.Hub"
            Layout.preferredWidth: Kirigami.Units.iconSizes.medium
            Layout.preferredHeight: Layout.preferredWidth
            Accessible.ignored: true
        }
        Kirigami.Heading {
            Layout.fillWidth: true
            level: 2
            wrapMode: Text.Wrap
            text: qsTr("Welcome to FluffyOS")
        }
        Controls.Button {
            Layout.minimumHeight: setup.rowHeight
            text: qsTr("Done")
            onClicked: setup.done()
        }
    }

    WidgetViewport {
        id: viewport
        Layout.fillWidth: true
        Layout.fillHeight: true
        keyboardScrolling: true
        contentHeight: groups.implicitHeight
        ColumnLayout {
            id: groups
            width: viewport.viewportWidth
            spacing: Kirigami.Units.smallSpacing

            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                text: qsTr("Your desktop is ready. Change or skip any of these settings.")
            }
            Flow {
                Layout.fillWidth: true
                spacing: Kirigami.Units.smallSpacing
                Controls.Button {
                    text: qsTr("Language and region")
                    onClicked: setup.desktopActions.activate("kde-language")
                }
                Controls.Button {
                    text: qsTr("Keyboard layout")
                    onClicked: setup.desktopActions.activate("kde-keyboard")
                }
            }

            Kirigami.Heading { level: 3; text: qsTr("Desktop appearance") }
            AccentGradient {
                Layout.fillWidth: true
                Layout.preferredHeight: 4
                radius: 1
                choice: setup.appearance.defaults
                Accessible.ignored: true
            }
            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                text: qsTr("The default is Fluffy Desktop with Fluffy Neon and Signature presence. Preview Classic or Minimal, or choose a different accent and wallpaper.")
            }
            Flow {
                Layout.fillWidth: true
                spacing: Kirigami.Units.smallSpacing
                Controls.Button { text: qsTr("Preview layouts"); onClicked: setup.layoutRequested() }
                Controls.Button { text: qsTr("Preview themes and wallpaper"); onClicked: setup.presetsRequested() }
                Controls.Button { text: qsTr("Personalise"); onClicked: setup.hubPageRequested(3) }
            }

            Kirigami.Heading { level: 3; text: qsTr("Downloads and graphics") }
            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                text: setup.connectionDescription()
            }
            Controls.Label {
                visible: setup.readiness.restartRequired
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                text: qsTr("The system reports that a restart is required.")
            }
            Flow {
                Layout.fillWidth: true
                spacing: Kirigami.Units.smallSpacing
                Controls.Button {
                    text: qsTr("Network settings")
                    onClicked: setup.desktopActions.activate("kde-network")
                }
                Controls.Button { text: qsTr("Graphics readiness"); onClicked: setup.readinessRequested() }
                Controls.Button {
                    text: qsTr("Additional Drivers")
                    onClicked: setup.desktopActions.activate("drivers")
                }
                Controls.Button {
                    text: qsTr("Refresh checks")
                    enabled: !setup.readiness.checking && !setup.desktopActions.inspectingLaunchers
                    onClicked: setup.refresh()
                }
            }
            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                text: setup.desktopActions.steamInstalled
                    ? qsTr("The Steam launcher is available. Steam handles its own download and sign-in.")
                    : qsTr("Steam setup is optional. The Steam launcher is not available yet.")
            }
            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                text: setup.desktopActions.inspectingLaunchers ? qsTr("Checking for Heroic…")
                    : !setup.desktopActions.flatpakStatusKnown ? qsTr("Heroic status is unavailable.")
                    : setup.desktopActions.flatpakLauncherInstalled("heroic") ? qsTr("Heroic is installed.")
                    : qsTr("Heroic is available separately in Discover when you are online.")
            }
            Flow {
                Layout.fillWidth: true
                spacing: Kirigami.Units.smallSpacing
                Controls.Button {
                    visible: setup.desktopActions.steamInstalled
                    text: qsTr("Open Steam")
                    onClicked: setup.desktopActions.activate("steam")
                }
                Controls.Button {
                    visible: setup.desktopActions.flatpakStatusKnown && setup.desktopActions.flatpakLauncherInstalled("heroic")
                    text: qsTr("Open Heroic")
                    onClicked: setup.desktopActions.activate("heroic")
                }
                Controls.Button {
                    text: qsTr("Find apps in Discover")
                    onClicked: setup.desktopActions.activate("discover")
                }
            }

            Kirigami.Heading { level: 3; text: qsTr("Windows apps and controllers") }
            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                text: qsTr("In Fluffy Bridge, choose an EXE or MSI you trust, such as a known game installer. Review its details before running it.")
            }
            Flow {
                Layout.fillWidth: true
                spacing: Kirigami.Units.smallSpacing
                Controls.Button { text: qsTr("Open Fluffy Bridge"); onClicked: setup.desktopActions.activate("bridge") }
                Controls.Button { text: qsTr("Controller setup"); onClicked: setup.couchRequested() }
                Controls.Button { text: qsTr("Sound and microphone"); onClicked: setup.desktopActions.activate("kde-audio") }
            }

            Kirigami.Heading { level: 3; text: qsTr("Updates, backup and recovery") }
            Flow {
                Layout.fillWidth: true
                spacing: Kirigami.Units.smallSpacing
                Controls.Button { text: qsTr("Open Updates"); onClicked: setup.desktopActions.activate("updates") }
                Controls.Button { text: qsTr("Open offline help"); onClicked: setup.hubPageRequested(4) }
            }
        }
    }
}
