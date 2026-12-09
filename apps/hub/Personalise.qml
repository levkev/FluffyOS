import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

ColumnLayout {
    id: editor

    required property var appearance
    required property var desktopActions

    property var appliedChoice: ({})
    property var draft: ({})
    property string editingRevision
    property string pickedRole
    readonly property bool editing: ["primary", "secondary", "tertiary", "material"]
        .some(role => draft[role] !== appliedChoice[role])
    readonly property bool conflict: editing && editingRevision !== appearance.revision
    readonly property bool validDraft: ["primary", "secondary", "tertiary"]
        .every(role => isHex(draft[role]))

    function isHex(value) {
        return typeof value === "string" && /^#[0-9a-fA-F]{6}$/.test(value);
    }

    function loadApplied() {
        appliedChoice = appearance.current;
        draft = appliedChoice;
        editingRevision = appearance.revision;
    }

    function stage(role, value) {
        const updated = Object.assign({}, draft);
        updated[role] = value;
        draft = updated;
    }

    function swatch(role) {
        return isHex(draft[role]) ? draft[role] : appearance.current[role];
    }

    Component.onCompleted: loadApplied()

    Connections {
        target: editor.appearance
        function onChanged() {
            if (!editor.editing) {
                editor.loadApplied();
            }
        }
    }

    property ColorDialog picker: ColorDialog {
        title: qsTr("Choose an accent")
        onAccepted: editor.stage(editor.pickedRole, selectedColor.toString())
    }

    Controls.ScrollView {
        id: scroll
        Layout.fillWidth: true
        Layout.fillHeight: true
        contentWidth: availableWidth

        ColumnLayout {
            width: scroll.availableWidth
            spacing: Kirigami.Units.largeSpacing


            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 84
                radius: Kirigami.Units.largeSpacing
                gradient: Gradient {
                    orientation: Gradient.Horizontal
                    GradientStop { position: 0; color: editor.swatch("primary") }
                    GradientStop { position: 0.5; color: editor.swatch("secondary") }
                    GradientStop { position: 1; color: editor.swatch("tertiary") }
                }

                CardSurface {
                    anchors.fill: parent
                    anchors.margins: Kirigami.Units.largeSpacing
                    accent: editor.swatch("primary")
                    translucent: editor.draft.material !== "solid"

                    Controls.Label {
                        anchors.centerIn: parent
                        text: qsTr("Card preview")
                    }
                }
            }

            ColumnLayout {
                Layout.fillWidth: true

                Repeater {
                    model: [
                        {role: "primary", label: qsTr("Primary accent")},
                        {role: "secondary", label: qsTr("Secondary accent")},
                        {role: "tertiary", label: qsTr("Tertiary accent")}
                    ]
                    delegate: RowLayout {
                        id: row
                        required property var modelData
                        Layout.fillWidth: true

                        Controls.Label {
                            text: row.modelData.label
                            Layout.fillWidth: true
                        }
                        Rectangle {
                            Layout.preferredWidth: 28
                            Layout.preferredHeight: 28
                            radius: 4
                            color: editor.swatch(row.modelData.role)
                            border.color: Kirigami.Theme.textColor
                        }
                        Controls.TextField {
                            Accessible.name: row.modelData.label
                            Layout.preferredWidth: 100
                            text: editor.draft[row.modelData.role] ?? ""
                            maximumLength: 7
                            onTextEdited: editor.stage(row.modelData.role, text)
                        }
                        Controls.Button {
                            text: qsTr("Choose…")
                            Accessible.name: qsTr("Choose %1").arg(row.modelData.label)
                            onClicked: {
                                editor.pickedRole = row.modelData.role;
                                editor.picker.selectedColor = editor.swatch(editor.pickedRole);
                                editor.picker.open();
                            }
                        }
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                Controls.Label {
                    text: qsTr("Card material")
                    Layout.fillWidth: true
                }
                Controls.ComboBox {
                    Accessible.name: qsTr("Card material")
                    model: [qsTr("Tinted"), qsTr("Solid")]
                    currentIndex: editor.draft.material === "solid" ? 1 : 0
                    onActivated: index => editor.stage("material", index === 1 ? "solid" : "tinted")
                }
            }

            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: qsTr("Applies to Fluffy Hub and the desktop cards.")
            }

            Controls.Button {
                text: qsTr("KDE System Settings")
                onClicked: editor.desktopActions.activate("kde-settings")
            }
        }
    }

    Controls.Label {
        Layout.fillWidth: true
        visible: text !== ""
        wrapMode: Text.WordWrap
        text: editor.conflict ? qsTr("Another window changed these settings. Reload the preview before applying.")
            : !editor.validDraft ? qsTr("Use six-digit hex colours such as #35D9F5.") : editor.appearance.error
    }

    Flow {
        Layout.fillWidth: true
        spacing: Kirigami.Units.smallSpacing

        Controls.Button {
            text: qsTr("Apply")
            enabled: editor.editing && editor.validDraft && !editor.conflict
            onClicked: {
                if (editor.appearance.apply(editor.editingRevision, editor.draft)) {
                    editor.loadApplied();
                }
            }
        }
        Controls.Button {
            text: editor.conflict ? qsTr("Reload preview") : qsTr("Discard preview")
            enabled: editor.editing
            onClicked: {
                editor.appearance.clearError();
                editor.loadApplied();
            }
        }
        Controls.Button {
            text: qsTr("Undo last apply")
            enabled: editor.appearance.canUndo && !editor.editing
            onClicked: editor.appearance.undo(editor.editingRevision)
        }
        Controls.Button {
            text: qsTr("Preview defaults")
            enabled: !editor.conflict
            onClicked: editor.draft = editor.appearance.defaults
        }
    }
}
