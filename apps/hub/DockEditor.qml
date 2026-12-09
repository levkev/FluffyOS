import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Controls.Dialog {
    id: editor

    required property var layout
    readonly property var edges: ["bottom", "top", "left", "right"]
    readonly property bool available: layout.current.id !== undefined
    readonly property bool editing: edge !== layout.current.edge || size !== layout.current.size
    readonly property bool vertical: edge === "left" || edge === "right"
    property string edge: "bottom"
    property int size: 54

    title: qsTr("Dock settings")
    modal: true
    anchors.centerIn: parent
    width: Math.min(parent.width - Kirigami.Units.largeSpacing * 2, 490)
    closePolicy: Controls.Popup.NoAutoClose

    function loadCurrent() {
        edge = layout.current.edge ?? "bottom";
        size = layout.current.size ?? 54;
    }

    onOpened: {
        loadCurrent();
        layout.refresh();
    }

    Connections {
        target: editor.layout
        function onChanged() {
            if (!editor.layout.busy) {
                editor.loadCurrent();
            }
        }
    }

    contentItem: ColumnLayout {
        spacing: Kirigami.Units.largeSpacing

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 110
            color: Kirigami.Theme.backgroundColor
            border.color: Kirigami.Theme.disabledTextColor
            radius: Kirigami.Units.smallSpacing
            visible: editor.available

            Rectangle {
                readonly property int thickness: Math.round(editor.size * 0.2)
                width: editor.vertical ? thickness : parent.width * 0.38
                height: editor.vertical ? parent.height * 0.56 : thickness
                x: editor.edge === "left" ? 4 : editor.edge === "right"
                    ? parent.width - width - 4 : (parent.width - width) / 2
                y: editor.edge === "top" ? 4 : editor.edge === "bottom"
                    ? parent.height - height - 4 : (parent.height - height) / 2
                color: Kirigami.Theme.highlightColor
                radius: Kirigami.Units.smallSpacing
            }
        }

        RowLayout {
            Layout.fillWidth: true
            visible: editor.available
            enabled: !editor.layout.pending && !editor.layout.busy
            Controls.Label {
                text: qsTr("Dock edge")
                Layout.fillWidth: true
            }
            Controls.ComboBox {
                Accessible.name: qsTr("Dock edge")
                model: [qsTr("Bottom"), qsTr("Top"), qsTr("Left"), qsTr("Right")]
                currentIndex: editor.edges.indexOf(editor.edge)
                onActivated: index => editor.edge = editor.edges[index]
            }
        }

        RowLayout {
            Layout.fillWidth: true
            visible: editor.available
            enabled: !editor.layout.pending && !editor.layout.busy
            Controls.Label { text: qsTr("Dock thickness") }
            Controls.Slider {
                Accessible.name: qsTr("Dock thickness")
                Layout.fillWidth: true
                from: 24
                to: 96
                stepSize: 1
                snapMode: Controls.Slider.SnapAlways
                value: editor.size
                onMoved: editor.size = value
            }
            Controls.Label { text: qsTr("%1 px").arg(editor.size) }
        }

        Controls.Label {
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
            text: editor.layout.error || (editor.layout.pending
                ? qsTr("The dock will revert after 15 seconds unless you keep the change.")
                : qsTr("Use Plasma Edit Mode for dock pins, panels and desktop widget placement."))
        }

        Flow {
            Layout.fillWidth: true
            spacing: Kirigami.Units.smallSpacing

            Controls.Button {
                text: editor.layout.pending ? qsTr("Keep change") : qsTr("Apply")
                enabled: editor.available && !editor.layout.busy && (editor.editing || editor.layout.pending)
                onClicked: {
                    if (editor.layout.pending) {
                        editor.layout.confirm();
                    } else {
                        editor.layout.apply(editor.edge, editor.size);
                    }
                }
            }
            Controls.Button {
                text: editor.layout.pending ? qsTr("Revert now") : qsTr("Undo last apply")
                enabled: editor.layout.canUndo && !editor.layout.busy
                onClicked: editor.layout.undo()
            }
            Controls.Button {
                text: qsTr("Fluffy Neon defaults")
                enabled: editor.available && !editor.layout.pending && !editor.layout.busy
                onClicked: {
                    editor.edge = "bottom";
                    editor.size = editor.layout.defaultSize;
                }
            }
            Controls.Button {
                text: qsTr("Close")
                enabled: !editor.layout.pending && !editor.layout.busy
                onClicked: editor.close()
            }
        }
    }
}
