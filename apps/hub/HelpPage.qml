import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

ColumnLayout {
    id: page

    required property string baseName
    required property var guide
    required property var desktopActions
    signal gamesRequested()

    readonly property var matches: guide.search(query.text)
    property int currentTopic: -1
    readonly property var article: matches[currentTopic] ?? null

    function openTopic(index) {
        currentTopic = index;
        viewport.contentY = 0;
        back.forceActiveFocus();
    }

    function showTopics() {
        const index = currentTopic;
        currentTopic = -1;
        const previous = results.itemAt(index);
        if (previous) {
            previous.forceActiveFocus();
        } else {
            query.forceActiveFocus();
        }
    }

    RowLayout {
        Layout.fillWidth: true
        Kirigami.Heading {
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
            text: qsTr("Desktop help")
            level: 2
        }
        Controls.Button {
            text: qsTr("About FluffyOS")
            onClicked: aboutDialog.open()
        }
    }

    Controls.Dialog {
        id: aboutDialog
        parent: Controls.Overlay.overlay
        anchors.centerIn: parent
        modal: true
        title: qsTr("About FluffyOS")
        width: Math.min(540, parent.width - 24)
        height: Math.min(implicitHeight, parent.height - 24)
        standardButtons: Controls.Dialog.Close
        onOpened: {
            page.guide.refreshPlasmaVersion();
            aboutScroll.contentY = 0;
            if (aboutScroll.contentHeight > aboutScroll.height) {
                aboutScroll.forceActiveFocus();
            } else {
                standardButton(Controls.Dialog.Close).forceActiveFocus();
            }
        }

        contentItem: WidgetViewport {
            id: aboutScroll
            readonly property real inset: Kirigami.Units.smallSpacing * 2
            implicitHeight: details.implicitHeight + 2 * inset
            contentHeight: implicitHeight
            activeFocusOnTab: true
            reserveScrollbarSpace: true
            keyboardScrolling: true
            Accessible.role: Accessible.Pane
            Accessible.name: aboutDialog.title

            ColumnLayout {
                id: details
                x: aboutScroll.inset
                y: aboutScroll.inset
                width: Math.max(0, aboutScroll.viewportWidth - 2 * aboutScroll.inset)
                spacing: Kirigami.Units.smallSpacing

                RowLayout {
                    spacing: Kirigami.Units.largeSpacing
                    Kirigami.Icon {
                        source: "org.fluffyos.Hub"
                        visible: valid
                        implicitWidth: Kirigami.Units.iconSizes.large
                        implicitHeight: implicitWidth
                        Accessible.ignored: true
                    }
                    GridLayout {
                        Layout.fillWidth: true
                        columns: 2
                        columnSpacing: Kirigami.Units.largeSpacing
                        component Detail: Controls.Label {
                            Layout.fillWidth: true
                            wrapMode: Text.Wrap
                            textFormat: Text.PlainText
                        }
                        Detail { text: qsTr("FluffyOS experience") }
                        Detail { text: page.guide.experienceVersion; font.bold: true }
                        Detail { text: qsTr("Fluffy Hub") }
                        Detail { text: Qt.application.version }
                        Detail { text: qsTr("Base system") }
                        Detail { text: page.baseName }
                        Detail { text: qsTr("KDE Plasma") }
                        Detail { text: page.guide.plasmaVersion }
                    }
                }

                Kirigami.Heading {
                    Layout.topMargin: Kirigami.Units.smallSpacing
                    level: 3
                    text: qsTr("Support")
                }
                Controls.Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    text: qsTr("This internal FluffyOS build has no published support period.")
                }
                Controls.Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    visible: text !== ""
                    text: page.guide.baseSupport
                }
                Kirigami.Heading {
                    Layout.topMargin: Kirigami.Units.smallSpacing
                    level: 3
                    text: qsTr("Credits and licences")
                }
                Controls.Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    text: qsTr("FluffyOS contributors built this desktop with Kubuntu, Ubuntu, KDE and Qt. The project owner supplied the logo, terminal artwork and wallpapers.")
                }
                Controls.Label {
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                    text: qsTr("FluffyOS code and artwork terms are under review. For each installed package, see its copyright file in /usr/share/doc/.")
                }
            }
        }
    }

    Controls.TextField {
        id: query
        Accessible.name: qsTr("Search the offline guide")
        Layout.fillWidth: true
        placeholderText: qsTr("Search the offline guide")
        maximumLength: 120
        onTextEdited: {
            page.currentTopic = -1;
            viewport.contentY = 0;
        }
        onAccepted: if (page.matches.length > 0) page.openTopic(0)
    }

    Controls.Button {
        id: back
        visible: page.article !== null
        text: qsTr("Back to topics")
        onClicked: page.showTopics()
    }

    WidgetViewport {
        id: viewport
        Layout.fillHeight: true
        Layout.fillWidth: true
        contentHeight: contents.implicitHeight
        keyboardScrolling: page.article !== null
        Accessible.role: Accessible.Pane
        Accessible.name: page.article?.title ?? ""

        ColumnLayout {
            id: contents
            width: viewport.viewportWidth
            spacing: Kirigami.Units.smallSpacing

            Repeater {
                id: results
                model: page.matches
                delegate: Controls.ItemDelegate {
                    required property var modelData
                    required property int index
                    Layout.fillWidth: true
                    visible: page.article === null
                    text: modelData.title
                    focusPolicy: Qt.StrongFocus
                    Accessible.role: Accessible.Button
                    Accessible.name: text
                    contentItem: Controls.Label {
                        text: parent.text
                        wrapMode: Text.WordWrap
                        Accessible.ignored: true
                    }
                    Keys.onReturnPressed: page.openTopic(index)
                    Keys.onEnterPressed: page.openTopic(index)
                    onClicked: page.openTopic(index)
                }
            }

            Controls.Label {
                visible: page.matches.length === 0
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: qsTr("No topics match your search.")
            }

            Kirigami.Heading {
                visible: page.article !== null
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                level: 3
                text: page.article?.title ?? ""
            }

            Controls.Label {
                visible: page.article !== null
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                textFormat: Text.PlainText
                text: page.article?.body ?? ""
            }

            Controls.Button {
                readonly property string actionId: page.article?.action ?? ""
                visible: actionId !== ""
                text: actionId === "bridge" ? qsTr("Open Fluffy Bridge")
                    : actionId === "games" ? qsTr("Open Games") : qsTr("Open Discover")
                onClicked: {
                    if (actionId === "games") {
                        page.gamesRequested();
                    } else {
                        page.desktopActions.activate(actionId);
                    }
                }
            }
        }
    }

    Controls.Button {
        text: qsTr("Preview support report")
        onClicked: {
            page.guide.clearStatus();
            reportDialog.open();
        }
    }

    Controls.Dialog {
        id: reportDialog

        parent: Controls.Overlay.overlay
        anchors.centerIn: parent
        modal: true
        title: qsTr("Support report")
        width: Math.min(530, parent.width - 24)
        height: Math.min(implicitHeight, parent.height - 24)
        standardButtons: Controls.Dialog.Close

        contentItem: ColumnLayout {
            spacing: Kirigami.Units.largeSpacing

            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: qsTr("The saved report contains the details shown below.")
            }

            WidgetViewport {
                id: reportScroll
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredHeight: Kirigami.Units.gridUnit * 9
                reserveScrollbarSpace: true
                contentHeight: reportText.implicitHeight
                Controls.TextArea {
                    id: reportText
                    width: reportScroll.viewportWidth
                    Accessible.name: qsTr("Support report")
                    readOnly: true
                    wrapMode: Text.Wrap
                    textFormat: TextEdit.PlainText
                    font.family: "monospace"
                    text: page.guide.report
                    Keys.onPressed: event => {
                        if (!(event.modifiers & Qt.ShiftModifier)) {
                            event.accepted = reportScroll.scrollByKey(event.key);
                        }
                    }
                }
            }

            Controls.Button {
                text: qsTr("Save report…")
                onClicked: reportFile.open()
            }

            Controls.Label {
                visible: text !== ""
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: page.guide.status
            }
        }
    }

    FileDialog {
        id: reportFile
        title: qsTr("Save the support report")
        fileMode: FileDialog.SaveFile
        defaultSuffix: "txt"
        nameFilters: [qsTr("Text files (*.txt)")]
        options: FileDialog.DontResolveSymlinks
        onAccepted: page.guide.saveReport(selectedFile)
    }
}
