import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Controls.Dialog {
    id: editor

    required property var appearance
    required property var profiles
    signal couchRequested()
    readonly property string selected: choices.currentValue ?? "fluffy"
    readonly property bool classic: selected === "classic"
    readonly property bool studio: selected === "studio"
    readonly property bool showWidgets: selected !== "minimal" && (!classic || classicWidgets.checked)

    parent: Controls.Overlay.overlay
    anchors.centerIn: parent
    title: qsTr("Desktop layout")
    modal: true
    width: Math.min(parent.width - Kirigami.Units.largeSpacing * 2, 480)
    height: Math.min(implicitHeight, parent.height - Kirigami.Units.largeSpacing * 2)
    standardButtons: profiles.pending ? Controls.Dialog.NoButton : Controls.Dialog.Close
    closePolicy: profiles.pending ? Controls.Popup.NoAutoClose : Controls.Popup.CloseOnEscape
    onOpened: refreshPreview()

    function refreshPreview() {
        profiles.loadLayout(selected, classicWidgets.checked);
    }

    contentItem: WidgetViewport {
        id: viewport
        reserveScrollbarSpace: true
        implicitHeight: form.implicitHeight
        contentHeight: form.implicitHeight

        ColumnLayout {
            id: form
            width: viewport.viewportWidth
            spacing: Kirigami.Units.largeSpacing

            Controls.ComboBox {
                id: choices
                Layout.fillWidth: true
                Accessible.name: qsTr("Layout preset")
                enabled: !editor.profiles.pending
                textRole: "label"
                valueRole: "key"
                model: [
                    {key: "fluffy", label: qsTr("Fluffy Desktop")},
                    {key: "classic", label: qsTr("Classic")},
                    {key: "studio", label: qsTr("Studio")},
                    {key: "minimal", label: qsTr("Minimal")}
                ]
                onActivated: editor.refreshPreview()
            }

            Rectangle {
                id: diagram
                Layout.fillWidth: true
                Layout.preferredHeight: 100
                radius: Kirigami.Units.smallSpacing
                color: Kirigami.Theme.backgroundColor
                border.color: Kirigami.Theme.disabledTextColor

                Rectangle {
                    visible: !editor.classic
                    anchors.top: parent.top
                    anchors.right: parent.right
                    anchors.margins: 5
                    width: editor.studio ? parent.width - 10 : parent.width * 0.29
                    height: editor.studio ? 7 : 9
                    radius: 2
                    color: editor.appearance.effective.secondary
                }
                Rectangle {
                    visible: editor.showWidgets
                    x: 8
                    y: 24
                    width: parent.width * 0.17
                    height: 44
                    radius: 4
                    color: Kirigami.Theme.alternateBackgroundColor
                    border.color: editor.appearance.effective.primary
                }
                Rectangle {
                    visible: editor.showWidgets
                    anchors.right: parent.right
                    anchors.rightMargin: 8
                    y: 19
                    width: parent.width * 0.21
                    height: 50
                    radius: 4
                    color: Kirigami.Theme.alternateBackgroundColor
                    border.color: editor.appearance.effective.tertiary
                }
                Rectangle {
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: editor.classic ? 2 : 5
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: editor.classic ? parent.width - 4 : parent.width * 0.35
                    height: 12
                    radius: editor.classic ? 2 : 4
                    color: editor.appearance.effective.primary
                }
            }

            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: ({
                    fluffy: qsTr("Centred dock, top-right status panel and FluffyOS desktop widgets."),
                    classic: qsTr("Bottom taskbar with the launcher, tasks, system tray and clock."),
                    studio: qsTr("Compact top bar with the tray, clock and desktop switcher. The dock stays at the bottom."),
                    minimal: qsTr("Dock and status panel only. Choose Fluffy Desktop to show the desktop widgets again.")
                })[editor.selected]
            }

            Controls.CheckBox {
                id: classicWidgets
                visible: editor.classic
                enabled: !editor.profiles.pending
                checked: true
                text: qsTr("Show FluffyOS desktop widgets")
                onClicked: editor.refreshPreview()
            }

            Flow {
                Layout.fillWidth: true
                spacing: Kirigami.Units.smallSpacing

                Controls.Button {
                    visible: !editor.profiles.pending
                    text: qsTr("Try layout")
                    enabled: editor.profiles.nativePreview.layout !== undefined
                    onClicked: editor.profiles.applyLayout()
                }
                Controls.Button {
                    visible: editor.profiles.pending
                    text: qsTr("Keep changes")
                    onClicked: editor.profiles.keep()
                }
                Controls.Button {
                    enabled: editor.profiles.canRestoreLayout
                    text: editor.profiles.pending ? qsTr("Revert now") : qsTr("Restore previous layout")
                    onClicked: editor.profiles.restore(editor.appearance.revision)
                }
                Controls.Button {
                    visible: !editor.profiles.pending
                    text: qsTr("Couch mode")
                    onClicked: {
                        editor.close();
                        editor.couchRequested();
                    }
                }
            }

            Controls.Label {
                Layout.fillWidth: true
                visible: text !== ""
                text: editor.profiles.message
                textFormat: Text.PlainText
                wrapMode: Text.WordWrap
                color: editor.profiles.hasError ? Kirigami.Theme.negativeTextColor : Kirigami.Theme.textColor
            }
        }
    }
}
