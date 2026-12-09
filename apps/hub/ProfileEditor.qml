import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Controls.Dialog {
    id: editor

    required property var appearance
    required property var profiles
    readonly property bool hasPreview: profiles.name !== ""
    readonly property var previewChoice: hasPreview ? profiles.preview : appearance.current

    parent: Controls.Overlay.overlay
    anchors.centerIn: parent
    title: qsTr("Appearance profiles")
    modal: true
    width: Math.min(parent.width - Kirigami.Units.largeSpacing * 2, 500)
    height: Math.min(implicitHeight, parent.height - Kirigami.Units.largeSpacing * 2)
    standardButtons: Controls.Dialog.Close
    onOpened: profiles.clear()

    FileDialog {
        id: importer
        title: qsTr("Open an appearance profile")
        nameFilters: [qsTr("FluffyOS profiles (*.fluffyprofile)")]
        options: FileDialog.DontResolveSymlinks
        onAccepted: {
            if (editor.profiles.load(selectedFile)) {
                paletteGroup.checked = true;
                cardsGroup.checked = true;
            }
        }
    }

    FileDialog {
        id: exporter
        title: qsTr("Save an appearance profile")
        fileMode: FileDialog.SaveFile
        defaultSuffix: "fluffyprofile"
        nameFilters: [qsTr("FluffyOS profiles (*.fluffyprofile)")]
        options: FileDialog.DontResolveSymlinks
        onAccepted: editor.profiles.save(selectedFile, profileName.text)
    }

    contentItem: WidgetViewport {
        id: viewport
        implicitHeight: form.implicitHeight
        contentHeight: form.implicitHeight

        ColumnLayout {
            id: form
            width: viewport.viewportWidth
            spacing: Kirigami.Units.largeSpacing

            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: qsTr("Profiles save the applied palette and card settings in a local file.")
            }

            RowLayout {
                Layout.fillWidth: true

                Controls.TextField {
                    id: profileName
                    Accessible.name: qsTr("Profile name")
                    Layout.fillWidth: true
                    placeholderText: qsTr("Profile name")
                    maximumLength: 64
                }
                Controls.Button {
                    text: qsTr("Export…")
                    enabled: profileName.text.trim() !== ""
                    onClicked: exporter.open()
                }
            }

            Controls.Button {
                text: qsTr("Import…")
                onClicked: importer.open()
            }

            ColumnLayout {
                Layout.fillWidth: true
                visible: editor.hasPreview

                Controls.Label {
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                    textFormat: Text.PlainText
                    text: editor.profiles.name
                    font.bold: true
                }

                AccentGradient {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 58
                    radius: 6
                    choice: editor.previewChoice

                    CardSurface {
                        anchors.fill: parent
                        anchors.margins: 6
                        choice: editor.previewChoice
                        accent: editor.previewChoice.primary

                        Controls.Label {
                            anchors.centerIn: parent
                            text: qsTr("Card preview")
                        }
                    }
                }

                Controls.CheckBox {
                    id: paletteGroup
                    text: qsTr("Palette and gradient")
                    checked: true
                }
                Controls.CheckBox {
                    id: cardsGroup
                    text: qsTr("Card material, opacity and radius")
                    checked: true
                }

                RowLayout {
                    Layout.fillWidth: true

                    Controls.Button {
                        text: qsTr("Apply profile")
                        enabled: paletteGroup.checked || cardsGroup.checked
                        onClicked: editor.profiles.apply(paletteGroup.checked, cardsGroup.checked)
                    }
                    Controls.Button {
                        text: qsTr("Discard preview")
                        onClicked: editor.profiles.clear()
                    }
                }
            }

            Controls.Button {
                text: qsTr("Restore previous profile")
                enabled: editor.appearance.canRestoreProfile
                onClicked: editor.profiles.restore(editor.appearance.revision)
            }

            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                textFormat: Text.PlainText
                visible: text !== ""
                color: editor.profiles.hasError ? Kirigami.Theme.negativeTextColor : Kirigami.Theme.textColor
                text: editor.profiles.message
            }
        }
    }
}
