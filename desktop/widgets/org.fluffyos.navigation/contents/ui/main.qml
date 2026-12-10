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
    implicitHeight: content.implicitHeight + 2 * metrics.largeSpacing

    DesktopServices { id: services }

    AppearanceSettings { id: settings }
    DensityMetrics {
        id: metrics
        density: settings.effective.density
    }

    CardSurface {
        id: surface
        appearance: settings
        visible: !root.layoutHidden
        anchors.fill: parent
        accent: settings.effective.primary
        choice: settings.effective
    }

    WidgetViewport {
        id: viewport
        visible: !root.layoutHidden
        anchors.fill: parent
        anchors.margins: metrics.largeSpacing
        contentHeight: content.implicitHeight

        ColumnLayout {
            id: content
            width: viewport.viewportWidth
            spacing: metrics.smallSpacing

            RowLayout {
                Layout.fillWidth: true
                Layout.bottomMargin: metrics.smallSpacing

                Image {
                    id: characterPortrait
                    visible: status === Image.Ready
                    Layout.preferredWidth: 54
                    Layout.preferredHeight: 44
                    fillMode: Image.PreserveAspectCrop
                    source: settings.effective.presence === "showcase"
                        ? "file:///usr/share/wallpapers/FluffyNeonCity/contents/images/1672x941.png" : ""
                    sourceClipRect: Qt.rect(720, 105, 500, 410)
                    asynchronous: true
                }
                Kirigami.Icon {
                    visible: settings.effective.presence !== "subtle" && !characterPortrait.visible
                    source: services.profileIcon
                    Layout.preferredWidth: 36
                    Layout.preferredHeight: 36
                }
                Controls.Label {
                    text: services.profileName
                    color: surface.textStyle.foreground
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
                    {label: qsTr("Settings"), icon: "preferences-desktop", symbolic: "configure", route: "settings"},
                    {label: qsTr("Power"), icon: "system-shutdown", route: "power"}
                ]
                delegate: Controls.ItemDelegate {
                    id: shortcut
                    required property var modelData
                    readonly property color ink: hovered || down || visualFocus
                        ? Kirigami.Theme.textColor : surface.textStyle.foreground
                    text: modelData.label
                    Accessible.role: Accessible.Button
                    Accessible.name: text
                    icon.name: modelData.icon
                    Layout.fillWidth: true
                    Layout.minimumHeight: metrics.rowHeight
                    contentItem: RowLayout {
                        spacing: metrics.smallSpacing
                        Kirigami.Icon {
                            source: settings.lightScheme
                                ? (shortcut.modelData.symbolic ?? shortcut.icon.name) + "-symbolic" : shortcut.icon.name
                            fallback: shortcut.icon.name
                            isMask: settings.lightScheme
                            color: shortcut.ink
                            Layout.preferredWidth: Kirigami.Units.iconSizes.smallMedium
                            Layout.preferredHeight: Layout.preferredWidth
                            Accessible.ignored: true
                        }
                        Controls.Label {
                            text: shortcut.text
                            color: shortcut.ink
                            Layout.fillWidth: true
                            wrapMode: Text.WordWrap
                            Accessible.ignored: true
                        }
                    }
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
