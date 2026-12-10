import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

ColumnLayout {
    id: editor

    required property var appearance
    required property var profiles
    required property var dockLayout
    required property var motion
    required property var desktopActions

    signal couchRequested()

    property var appliedChoice: ({})
    property var draft: ({})
    property string editingRevision
    property string pickedRole
    readonly property var paletteRoles: ["primary", "secondary", "tertiary", "gradient"]
    readonly property var cardRoles: ["material", "cardOpacity", "cardRadius", "cardTint"]
    readonly property var tintOptions: ["system", "ice", "plum", "graphite", "forest"]
    readonly property var directions: ["right", "left", "down", "up", "off"]
    readonly property var presenceOptions: [
        {value: "subtle", label: qsTr("Subtle"), description: qsTr("Keep the logo and use a plain Desktop Help card.")},
        {value: "signature", label: qsTr("Signature"), description: qsTr("Show your profile avatar and the Fluffy Assistant card.")},
        {value: "showcase", label: qsTr("Showcase"), description: qsTr("Feature a static portrait from Fluffy Neon City beside your profile name.")}
    ]
    readonly property var presenceChoice: presenceOptions.find(option => option.value === draft.presence)
    readonly property var previewChoice: Object.assign({}, appearance.defaults, draft, {
        primary: swatch("primary"), secondary: swatch("secondary"), tertiary: swatch("tertiary")
    }, appearance.schemeOverrides)
    readonly property bool editing: paletteRoles.concat(cardRoles, ["density", "presence"])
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

    function stageRoles(roles, values) {
        const updated = Object.assign({}, draft);
        for (const role of roles) {
            updated[role] = values[role];
        }
        draft = updated;
    }

    function swatch(role) {
        return isHex(draft[role]) ? draft[role] : appearance.current[role];
    }

    Component.onCompleted: loadApplied()

    DensityMetrics {
        id: metrics
        density: editor.draft.density ?? "comfortable"
    }

    Connections {
        target: editor.appearance
        function onChanged() {
            if (!editor.editing) {
                editor.loadApplied();
            }
        }
    }

    DockEditor {
        id: dockEditor
        layout: editor.dockLayout
    }

    LayoutEditor {
        id: layoutEditor
        appearance: editor.appearance
        profiles: editor.profiles
        onCouchRequested: editor.couchRequested()
    }

    MotionEditor {
        id: motionEditor
        motion: editor.motion
        desktopActions: editor.desktopActions
    }

    ProfileEditor {
        id: profileEditor
        appearance: editor.appearance
        profiles: editor.profiles
    }

    property ColorDialog picker: ColorDialog {
        title: qsTr("Choose an accent")
        onAccepted: editor.stage(editor.pickedRole, selectedColor.toString())
    }

    WidgetViewport {
        id: scroll
        Layout.fillWidth: true
        Layout.fillHeight: true
        contentHeight: settingsContent.implicitHeight

        ColumnLayout {
            id: settingsContent
            width: scroll.viewportWidth
            spacing: metrics.largeSpacing

            AccentGradient {
                Layout.fillWidth: true
                Layout.preferredHeight: 84
                radius: Kirigami.Units.largeSpacing
                choice: editor.previewChoice

                CardSurface {
                    id: sampleCard
                    appearance: editor.appearance
                    anchors.fill: parent
                    anchors.margins: metrics.largeSpacing
                    accent: editor.previewChoice.primary
                    choice: editor.previewChoice

                    Controls.Label {
                        anchors.centerIn: parent
                        color: sampleCard.textStyle.foreground
                        text: qsTr("Card preview")
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: metrics.smallSpacing
                Controls.Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    text: qsTr("Interface density")
                    Accessible.ignored: true
                }
                Controls.ComboBox {
                    Accessible.name: qsTr("Interface density")
                    wheelEnabled: false
                    model: metrics.choices
                    textRole: "label"
                    valueRole: "value"
                    currentIndex: metrics.choices.findIndex(choice => choice.value === metrics.density)
                    Layout.minimumHeight: metrics.rowHeight
                    onActivated: editor.stage("density", currentValue)
                }
            }

            Flow {
                Layout.fillWidth: true
                spacing: metrics.smallSpacing
                Controls.Button {
                    height: Math.max(implicitHeight, metrics.rowHeight)
                    text: qsTr("Reset density")
                    enabled: metrics.density !== editor.appearance.defaults.density
                    onClicked: editor.stage("density", editor.appearance.defaults.density)
                }
                Controls.Button {
                    height: Math.max(implicitHeight, metrics.rowHeight)
                    text: qsTr("Plasma font size")
                    onClicked: editor.desktopActions.activate("kde-fonts")
                }
            }

            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                visible: editor.appearance.highContrast
                text: qsTr("High contrast uses opaque cards. Your palette and material choices return with another colour scheme.")
            }

            Controls.Button {
                text: qsTr("Plasma colour schemes")
                onClicked: editor.desktopActions.activate("kde-colours")
            }

            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                visible: editor.appearance.lightScheme
                text: qsTr("Fluffy Dawn uses its own accents. Your saved accents return with another colour scheme.")
            }

            RowLayout {
                Layout.fillWidth: true
                Controls.Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    text: qsTr("Character presence")
                    Accessible.ignored: true
                }
                Controls.ComboBox {
                    Accessible.name: qsTr("Character presence")
                    model: editor.presenceOptions
                    textRole: "label"
                    valueRole: "value"
                    currentIndex: editor.presenceOptions.indexOf(editor.presenceChoice)
                    Layout.minimumHeight: metrics.rowHeight
                    onActivated: editor.stage("presence", currentValue)
                }
            }

            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: editor.presenceChoice?.description ?? ""
            }

            Flow {
                Layout.fillWidth: true
                spacing: metrics.smallSpacing
                Controls.Button {
                    height: Math.max(implicitHeight, metrics.rowHeight)
                    text: qsTr("Reset presence")
                    enabled: editor.draft.presence !== editor.appearance.defaults.presence
                    onClicked: editor.stage("presence", editor.appearance.defaults.presence)
                }
                Controls.Button {
                    height: Math.max(implicitHeight, metrics.rowHeight)
                    text: editor.appearance.quiet ? qsTr("Restore my look") : qsTr("Quiet desktop")
                    enabled: !editor.conflict && !editor.profiles.pending
                    onClicked: {
                        if (editor.appearance.setQuiet(editor.appearance.revision, !editor.appearance.quiet)) {
                            editor.editingRevision = editor.appearance.revision;
                        }
                    }
                }
            }

            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                visible: editor.appearance.quiet
                text: qsTr("Quiet desktop is active. Your saved character presence returns when you restore your look.")
            }

            Flow {
                Layout.fillWidth: true
                spacing: metrics.smallSpacing
                visible: !editor.appearance.lightScheme

                Controls.Button {
                    text: qsTr("Reset palette")
                    onClicked: editor.stageRoles(editor.paletteRoles, editor.appearance.defaults)
                }
                Controls.Button {
                    text: qsTr("Ocean palette")
                    onClicked: editor.stageRoles(editor.paletteRoles, {
                        primary: "#4DE0BC", secondary: "#458CF4", tertiary: "#B5E57B", gradient: "down"
                    })
                }
                Controls.Button {
                    text: qsTr("Ember palette")
                    onClicked: editor.stageRoles(editor.paletteRoles, {
                        primary: "#FFBE68", secondary: "#EC6E64", tertiary: "#E8D8A6", gradient: "left"
                    })
                }
            }

            Controls.Button {
                text: qsTr("Appearance profiles")
                onClicked: profileEditor.open()
            }

            Controls.Button {
                text: qsTr("Desktop layout")
                enabled: !editor.dockLayout.busy && !editor.dockLayout.pending
                onClicked: layoutEditor.open()
            }

            ColumnLayout {
                Layout.fillWidth: true
                visible: !editor.appearance.lightScheme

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
                    text: qsTr("Gradient direction")
                    Layout.fillWidth: true
                }
                Controls.ComboBox {
                    Accessible.name: qsTr("Gradient direction")
                    model: [qsTr("Left to right"), qsTr("Right to left"), qsTr("Top to bottom"),
                            qsTr("Bottom to top"), qsTr("Off")]
                    currentIndex: editor.directions.indexOf(editor.draft.gradient)
                    onActivated: index => editor.stage("gradient", editor.directions[index])
                }
            }

            RowLayout {
                Layout.fillWidth: true
                Controls.Label {
                    text: qsTr("Card material")
                    Layout.fillWidth: true
                    Accessible.ignored: true
                }
                Controls.ComboBox {
                    Accessible.name: qsTr("Card material")
                    model: [qsTr("Tinted"), qsTr("Solid")]
                    currentIndex: editor.draft.material === "solid" ? 1 : 0
                    onActivated: index => editor.stage("material", index === 1 ? "solid" : "tinted")
                }
            }

            RowLayout {
                Layout.fillWidth: true
                Controls.Label {
                    text: qsTr("Card tint")
                    Layout.fillWidth: true
                    Accessible.ignored: true
                }
                Controls.ComboBox {
                    Accessible.name: qsTr("Card tint")
                    model: [qsTr("System colour"), qsTr("Ice blue"), qsTr("Plum"), qsTr("Graphite"), qsTr("Forest green")]
                    currentIndex: editor.tintOptions.indexOf(editor.draft.cardTint)
                    onActivated: index => editor.stage("cardTint", editor.tintOptions[index])
                }
            }

            RowLayout {
                Layout.fillWidth: true
                Controls.Label {
                    text: qsTr("Tinted card opacity")
                    Accessible.ignored: true
                }
                Controls.Slider {
                    Accessible.name: qsTr("Tinted card opacity")
                    Layout.fillWidth: true
                    enabled: editor.draft.material === "tinted"
                    from: sampleCard.minimumOpacity
                    to: 100
                    stepSize: 1
                    snapMode: Controls.Slider.SnapAlways
                    value: Math.max(from, editor.draft.cardOpacity ?? from)
                    onMoved: editor.stage("cardOpacity", value)
                }
                Controls.Label { text: qsTr("%1%").arg(Math.max(sampleCard.minimumOpacity, editor.draft.cardOpacity ?? 89)) }
            }

            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: {
                    const style = sampleCard.textStyle;
                    const ratio = Math.floor(style.ratio * 100) / 100;
                    const estimate = ratio.toLocaleString(Qt.locale(), "f", 2);
                    return style.meetsTarget ? qsTr("Card text contrast meets the target (%1:1).").arg(estimate)
                        : qsTr("Card text contrast is below the target (%1:1). Increase opacity or use a solid card.").arg(estimate);
                }
            }

            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                visible: editor.previewChoice.material === "tinted" && sampleCard.color.a < 1
                text: qsTr("Minimum estimate for card text over any wallpaper.")
            }

            RowLayout {
                Layout.fillWidth: true
                Controls.Label { text: qsTr("Card corner radius") }
                Controls.Slider {
                    Accessible.name: qsTr("Card corner radius")
                    Layout.fillWidth: true
                    from: 0
                    to: 24
                    stepSize: 1
                    snapMode: Controls.Slider.SnapAlways
                    value: editor.draft.cardRadius ?? from
                    onMoved: editor.stage("cardRadius", value)
                }
                Controls.Label { text: qsTr("%1 px").arg(editor.draft.cardRadius ?? 8) }
            }

            Controls.Button {
                text: qsTr("Reset cards")
                onClicked: editor.stageRoles(editor.cardRoles, editor.appearance.defaults)
            }

            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: qsTr("Applies to Fluffy Hub and the desktop cards.")
            }

            Controls.Button {
                text: qsTr("Dock settings")
                onClicked: dockEditor.open()
            }

            Controls.Button {
                text: qsTr("Motion settings")
                onClicked: motionEditor.open()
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
        spacing: metrics.smallSpacing

        Controls.Button {
            height: Math.max(implicitHeight, metrics.rowHeight)
            text: qsTr("Apply")
            enabled: editor.editing && editor.validDraft && !editor.conflict
            onClicked: {
                if (editor.appearance.apply(editor.editingRevision, editor.draft)) {
                    editor.loadApplied();
                }
            }
        }
        Controls.Button {
            height: Math.max(implicitHeight, metrics.rowHeight)
            text: editor.conflict ? qsTr("Reload preview") : qsTr("Discard preview")
            enabled: editor.editing
            onClicked: {
                editor.appearance.clearError();
                editor.loadApplied();
            }
        }
        Controls.Button {
            height: Math.max(implicitHeight, metrics.rowHeight)
            text: qsTr("Undo last apply")
            enabled: editor.appearance.canUndo && !editor.editing
            onClicked: editor.appearance.undo(editor.editingRevision)
        }
    }
}
