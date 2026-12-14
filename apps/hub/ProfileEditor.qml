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
    readonly property var renderedChoice: Object.assign({}, appearance.current, previewChoice, appearance.schemeOverrides)
    readonly property var presetNames: ({"fluffy-neon": "Fluffy Neon", "cyber-ice": "Cyber Ice",
        "sakura-night": "Sakura Night", "midnight-stealth": "Midnight Stealth",
        "light": qsTr("Light"), "forest-green": qsTr("Forest Green")})
    readonly property var presetIds: ["fluffy-neon", "cyber-ice", "sakura-night", "midnight-stealth",
        "light", "forest-green"]

    DensityMetrics {
        id: metrics
        density: editor.previewChoice.density ?? editor.appearance.current.density
    }

    parent: Controls.Overlay.overlay
    anchors.centerIn: parent
    title: qsTr("Presets and profiles")
    modal: true
    width: Math.min(parent.width - Kirigami.Units.largeSpacing * 2, 500)
    height: Math.min(implicitHeight, parent.height - Kirigami.Units.largeSpacing * 2)
    standardButtons: profiles.pending ? Controls.Dialog.NoButton : Controls.Dialog.Close
    closePolicy: profiles.pending ? Controls.Popup.NoAutoClose : Controls.Popup.CloseOnEscape
    onOpened: profiles.clear()

    function selectedNativeGroups() {
        return Object.keys(profiles.nativePreview).filter(key => {
            for (let index = 0; index < nativeChoices.count; ++index) {
                const option = nativeChoices.itemAt(index);
                if (option && option.modelData === key) {
                    return option.enabled && option.checked;
                }
            }
            return false;
        });
    }

    function nativeDescription(group) {
        const values = profiles.nativePreview[group];
        if (!values) {
            return "";
        }
        switch (group) {
        case "dock":
            const edges = {top: qsTr("Top"), bottom: qsTr("Bottom"), left: qsTr("Left"), right: qsTr("Right")};
            return qsTr("Dock · %1, %2 px").arg(edges[values.edge]).arg(values.size);
        case "widgets":
            const labels = {system: qsTr("System"), games: qsTr("Games"), help: qsTr("Assistant")};
            const cards = values.order.split(",").filter(key => values[key]).map(key => labels[key]);
            return qsTr("Visible cards · %1").arg(cards.length ? cards.join(", ") : qsTr("None"));
        case "wallpaper": {
            const identifier = values.artwork || "fluffy-neon";
            const alternate = identifier.endsWith("-2");
            const name = presetNames[alternate ? identifier.slice(0, -2) : identifier];
            const variant = alternate ? qsTr("Wallpaper 2") : qsTr("Wallpaper 1");
            if (values.placement) {
                return qsTr("%1 · %2 · %3").arg(name).arg(variant)
                    .arg(values.placement === "fit" ? qsTr("Fit") : qsTr("Centre"));
            }
            return qsTr("%1 · %2 · Focus %3%, %4%").arg(name).arg(variant).arg(values.x).arg(values.y);
        }
        case "motion":
            return values.factor === 0 ? qsTr("Reduced motion") : qsTr("Animation speed · %1×").arg(values.factor);
        }
        return "";
    }

    FileDialog {
        id: importer
        title: qsTr("Open an appearance profile")
        nameFilters: [qsTr("FluffyOS profiles (*.fluffyprofile)")]
        options: FileDialog.DontResolveSymlinks
        onAccepted: {
            if (editor.profiles.load(selectedFile)) {
                paletteGroup.checked = true;
                cardsGroup.checked = true;
                densityGroup.checked = true;
                presenceGroup.checked = true;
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
        onAccepted: editor.profiles.save(selectedFile, profileName.text, includeNative.checked)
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

            RowLayout {
                Layout.fillWidth: true
                enabled: !editor.profiles.pending

                Controls.ComboBox {
                    id: presets
                    Accessible.name: qsTr("Appearance preset")
                    Layout.fillWidth: true
                    model: editor.presetIds.map(identifier => editor.presetNames[identifier])
                }
            }

            RowLayout {
                Layout.fillWidth: true
                enabled: !editor.profiles.pending

                Controls.ComboBox {
                    id: wallpaperVariant
                    Accessible.name: qsTr("Preset wallpaper")
                    Layout.fillWidth: true
                    model: [qsTr("Wallpaper 1"), qsTr("Wallpaper 2")]
                }
                Controls.Button {
                    text: qsTr("Preview preset")
                    onClicked: {
                        if (editor.profiles.loadPreset(editor.presetIds[presets.currentIndex],
                                                       wallpaperVariant.currentIndex === 1)) {
                            paletteGroup.checked = true;
                            cardsGroup.checked = true;
                            presenceGroup.checked = true;
                        }
                    }
                }
            }

            Controls.Label {
                Layout.fillWidth: true
                visible: !editor.hasPreview
                wrapMode: Text.WordWrap
                text: qsTr("Save a local profile and choose which settings to apply when importing.")
            }

            RowLayout {
                Layout.fillWidth: true
                visible: !editor.hasPreview
                enabled: !editor.profiles.pending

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

            Controls.CheckBox {
                id: includeNative
                Layout.fillWidth: true
                visible: !editor.hasPreview
                enabled: !editor.profiles.pending
                text: qsTr("Include supported Plasma settings")
            }

            Controls.Label {
                visible: !editor.hasPreview && includeNative.checked
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: qsTr("Includes the dock, desktop card order and visibility, animation speed, and the bundled wallpaper and crop when in use. Custom images stay on this device.")
            }

            Controls.Button {
                visible: !editor.hasPreview
                enabled: !editor.profiles.pending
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
                    Layout.preferredHeight: 58 + 2 * (metrics.largeSpacing - Kirigami.Units.largeSpacing)
                    radius: 6
                    choice: editor.renderedChoice

                    CardSurface {
                        id: sampleCard
                        appearance: editor.appearance
                        anchors.fill: parent
                        anchors.margins: metrics.smallSpacing
                        choice: editor.renderedChoice
                        accent: editor.renderedChoice.primary

                        Controls.Label {
                            color: sampleCard.textStyle.foreground
                            anchors.centerIn: parent
                            text: qsTr("Card preview")
                        }
                    }
                }

                FocalImage {
                    readonly property var picture: editor.profiles.nativePreview.wallpaper || {}
                    // Native profiles apply to the primary desktop even if the Hub has moved.
                    readonly property var targetScreen: Qt.application.screens[0]
                    readonly property real targetWidth: targetScreen?.width || Screen.width || 1920
                    readonly property real aspect: targetWidth / (targetScreen?.height || Screen.height || 1080)
                    Layout.alignment: Qt.AlignHCenter
                    Layout.preferredWidth: Math.min(parent.width, 170 * aspect)
                    Layout.preferredHeight: Layout.preferredWidth / aspect
                    imageUrl: String(editor.profiles.wallpaperPreview)
                    visible: imageUrl !== ""
                    placement: picture.placement || "fill"
                    focusX: picture.x ?? 50
                    focusY: picture.y ?? 50
                    centreScale: width / targetWidth
                    decodeLimit: 520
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

                Controls.CheckBox {
                    id: densityGroup
                    visible: editor.previewChoice.density !== undefined
                    text: qsTr("Interface density · %1").arg(metrics.labelFor(editor.previewChoice.density))
                    checked: true
                }

                Controls.CheckBox {
                    id: presenceGroup
                    visible: editor.previewChoice.presence !== undefined
                    text: {
                        const labels = {
                            subtle: qsTranslate("Personalise", "Subtle"),
                            signature: qsTranslate("Personalise", "Signature"),
                            showcase: qsTranslate("Personalise", "Showcase")
                        };
                        return qsTr("Character presence · %1").arg(labels[editor.previewChoice.presence] ?? "");
                    }
                    checked: true
                }

                Repeater {
                    id: nativeChoices
                    model: Object.keys(editor.profiles.nativePreview)
                    delegate: Controls.CheckBox {
                        required property string modelData
                        Layout.fillWidth: true
                        enabled: editor.profiles.availableNativeGroups.includes(modelData)
                        checked: enabled
                        text: enabled ? editor.nativeDescription(modelData)
                            : qsTr("%1 · unavailable here").arg(editor.nativeDescription(modelData))
                    }
                }

                Controls.Label {
                    visible: editor.profiles.nativePreview.wallpaper !== undefined
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    text: qsTr("Wallpaper and card settings target the primary display.")
                }

                RowLayout {
                    Layout.fillWidth: true

                    Controls.Button {
                        text: qsTr("Apply profile")
                        enabled: paletteGroup.checked || cardsGroup.checked || (densityGroup.visible && densityGroup.checked)
                            || (presenceGroup.visible && presenceGroup.checked)
                            || editor.selectedNativeGroups().length > 0
                        onClicked: editor.profiles.apply(paletteGroup.checked, cardsGroup.checked,
                            editor.selectedNativeGroups(), densityGroup.visible && densityGroup.checked,
                            presenceGroup.visible && presenceGroup.checked)
                    }
                    Controls.Button {
                        text: qsTr("Discard preview")
                        onClicked: editor.profiles.clear()
                    }
                }
            }

            Flow {
                Layout.fillWidth: true
                spacing: Kirigami.Units.smallSpacing

                Controls.Button {
                    visible: editor.profiles.pending
                    text: qsTr("Keep changes")
                    onClicked: editor.profiles.keep()
                }
                Controls.Button {
                    text: editor.profiles.pending ? qsTr("Revert now") : qsTr("Restore previous profile")
                    enabled: editor.profiles.canRestore
                    onClicked: editor.profiles.restore(editor.appearance.revision)
                }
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
