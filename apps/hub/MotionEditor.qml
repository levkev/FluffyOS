import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Controls.Dialog {
    id: editor

    required property var motion
    required property var desktopActions
    readonly property var factors: [0, 0.5, 1, 2]
    property real baseline: 1
    property real draft: 1
    property bool sampleAtEnd: false

    title: qsTr("Motion settings")
    modal: true
    parent: Controls.Overlay.overlay
    anchors.centerIn: parent
    width: Math.min(parent.width - Kirigami.Units.largeSpacing * 2, 490)
    height: Math.min(implicitHeight, parent.height - Kirigami.Units.largeSpacing * 2)
    standardButtons: Controls.Dialog.Close

    function loadCurrent() {
        baseline = motion.factor;
        draft = baseline;
        sampleAtEnd = false;
    }

    onOpened: {
        motion.refresh();
        loadCurrent();
    }

    Connections {
        target: editor.motion
        function onChanged() {
            editor.loadCurrent();
        }
    }

    contentItem: WidgetViewport {
        id: viewport
        reserveScrollbarSpace: true
        keyboardScrolling: true
        implicitHeight: form.implicitHeight
        contentHeight: form.implicitHeight

        ColumnLayout {
            id: form
            width: viewport.viewportWidth
            spacing: Kirigami.Units.largeSpacing

            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: qsTr("This preference applies to Plasma and apps that follow the system motion setting.")
            }
            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                Accessible.ignored: true
                text: qsTr("Animation speed")
            }
            Controls.ComboBox {
                Layout.fillWidth: true
                Accessible.name: qsTr("Animation speed")
                enabled: editor.motion.writable
                model: [qsTr("Reduced motion"), qsTr("Fast"), qsTr("Normal"), qsTr("Slow")]
                currentIndex: editor.factors.indexOf(editor.draft)
                displayText: currentIndex < 0 ? qsTr("Custom duration (%1×)").arg(editor.draft) : currentText
                onActivated: index => editor.draft = editor.factors[index]
            }
            Rectangle {
                id: track
                Layout.fillWidth: true
                Layout.preferredHeight: 38
                color: Kirigami.Theme.backgroundColor
                border.color: Kirigami.Theme.disabledTextColor
                radius: Kirigami.Units.smallSpacing

                Rectangle {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 22
                    height: 22
                    x: editor.sampleAtEnd ? track.width - width - 8 : 8
                    radius: 6
                    color: Kirigami.Theme.highlightColor

                    Behavior on x {
                        enabled: editor.draft > 0 && editor.motion.factor > 0
                        NumberAnimation {
                            duration: Math.min(2000, Math.round(240 * editor.draft))
                            easing.type: Easing.InOutQuad
                        }
                    }
                }
            }
            Flow {
                Layout.fillWidth: true
                spacing: Kirigami.Units.smallSpacing

                Controls.Button {
                    text: qsTr("Preview motion")
                    onClicked: editor.sampleAtEnd = !editor.sampleAtEnd
                }
                Controls.Button {
                    text: qsTr("Apply")
                    enabled: editor.motion.writable && editor.draft !== editor.baseline
                    onClicked: editor.motion.apply(editor.baseline, editor.draft)
                }
                Controls.Button {
                    text: qsTr("Undo last apply")
                    enabled: editor.motion.writable && editor.motion.canUndo
                    onClicked: editor.motion.undo()
                }
                Controls.Button {
                    text: qsTr("Preview normal speed")
                    enabled: editor.motion.writable && editor.draft !== 1
                    onClicked: editor.draft = 1
                }
            }
            Controls.Button {
                text: qsTr("Plasma Animations")
                onClicked: editor.desktopActions.activate("kde-animations")
            }
            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                visible: text !== ""
                text: editor.motion.error || (editor.motion.writable ? "" : qsTr("The system animation speed is read-only."))
            }
        }
    }
}
