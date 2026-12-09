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

    title: qsTr("Fluffy Hub")
    width: 700
    height: 460
    visible: true

    pageStack.initialPage: Kirigami.Page {
        title: qsTr("Fluffy Hub")

        ColumnLayout {
            anchors.fill: parent

            Controls.TabBar {
                id: tabs
                Layout.fillWidth: true
                currentIndex: ["home", "games", "tools", "settings", "help"].indexOf(window.initialSection)

                Controls.TabButton { text: qsTr("Home") }
                Controls.TabButton { text: qsTr("Games") }
                Controls.TabButton { text: qsTr("Tools") }
                Controls.TabButton { text: qsTr("Settings") }
                Controls.TabButton { text: qsTr("Help") }
            }

            Loader {
                Layout.fillWidth: true
                Layout.fillHeight: true
                sourceComponent: [home, games, tools, settings, help][tabs.currentIndex]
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
        id: home
        Kirigami.FormLayout {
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
        ColumnLayout {
            Kirigami.Heading { text: qsTr("Game launchers"); level: 2 }
            Controls.Button {
                text: qsTr("Open Steam")
                visible: desktopActions.hasExecutable("steam")
                onClicked: desktopActions.activate("steam")
            }
            Controls.Button {
                text: qsTr("Open Heroic")
                visible: desktopActions.hasExecutable("heroic")
                onClicked: desktopActions.activate("heroic")
            }
            Controls.Button {
                text: qsTr("Browse applications in Discover")
                onClicked: desktopActions.activate("discover")
            }
            Item { Layout.fillHeight: true }
        }
    }

    Component {
        id: tools
        ColumnLayout {
            Kirigami.Heading { text: qsTr("Fluffy Tools"); level: 2 }
            Controls.Button {
                text: qsTr("System Monitor")
                onClicked: desktopActions.activate("monitor")
            }
            Controls.Button {
                text: qsTr("Search installed applications")
                onClicked: desktopActions.activate("apps")
            }
            Item { Layout.fillHeight: true }
        }
    }

    Component {
        id: settings
        ColumnLayout {
            Kirigami.Heading { text: qsTr("Desktop settings"); level: 2 }
            Controls.Button {
                text: qsTr("KDE System Settings")
                onClicked: desktopActions.activate("kde-settings")
            }
            Item { Layout.fillHeight: true }
        }
    }

    Component {
        id: help
        ColumnLayout {
            Kirigami.Heading { text: qsTr("Desktop help"); level: 2 }
            Controls.Label {
                Layout.fillWidth: true
                text: qsTr("Use the dock to switch between windows. Press Alt+Space to search for applications. To move or remove a desktop widget, right-click an empty area of the desktop and enter Edit Mode.")
                wrapMode: Text.WordWrap
            }
            Item { Layout.fillHeight: true }
        }
    }
}
