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
    implicitWidth: 224
    implicitHeight: content.implicitHeight + 2 * Kirigami.Units.largeSpacing

    DesktopServices { id: services }

    AppearanceSettings { id: appearance }

    CardSurface {
        visible: !root.layoutHidden
        anchors.fill: parent
        accent: appearance.effective.primary
        choice: appearance.effective
    }

    WidgetViewport {
        id: viewport
        visible: !root.layoutHidden
        anchors.fill: parent
        anchors.margins: Kirigami.Units.largeSpacing
        contentHeight: content.implicitHeight

        ColumnLayout {
            id: content
            width: viewport.viewportWidth
            spacing: Kirigami.Units.smallSpacing

            RowLayout {
                Layout.fillWidth: true
                Layout.bottomMargin: Kirigami.Units.smallSpacing

                Kirigami.Icon {
                    source: services.profileIcon
                    Layout.preferredWidth: 36
                    Layout.preferredHeight: 36
                }
                Controls.Label {
                    text: services.profileName
                    font.bold: true
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }
            }

            Repeater {
                model: [
                    {label: qsTr("Home"), icon: "go-home", route: "home"},
                    {label: qsTr("Games"), icon: "applications-games", route: "games"},
                    {label: qsTr("Apps"), icon: "system-search", route: "apps"},
                    {label: qsTr("Fluffy Tools"), icon: "applications-utilities", route: "tools"},
                    {label: qsTr("Settings"), icon: "preferences-desktop", route: "settings"},
                    {label: qsTr("Power"), icon: "system-shutdown", route: "power"}
                ]
                delegate: Controls.ItemDelegate {
                    required property var modelData
                    text: modelData.label
                    icon.name: modelData.icon
                    Layout.fillWidth: true
                    onClicked: services.activate(modelData.route)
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
}
