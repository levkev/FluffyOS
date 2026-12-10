import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Controls.Dialog {
    id: couch

    required property var desktopActions
    property string density: "comfortable"
    property bool showFeedback: false

    DensityMetrics {
        id: metrics
        density: couch.density
    }

    title: qsTr("Couch mode")
    parent: Controls.Overlay.overlay
    anchors.centerIn: parent
    width: Math.min(parent.width - Kirigami.Units.largeSpacing * 2, 530)
    height: Math.min(implicitHeight, parent.height - Kirigami.Units.largeSpacing * 2)
    modal: true
    standardButtons: Controls.Dialog.Close
    onOpened: {
        showFeedback = false;
        desktopActions.refreshLaunchers();
        pairing.forceActiveFocus(Qt.TabFocusReason);
    }

    function activate(action) {
        showFeedback = true;
        desktopActions.activate(action);
    }

    contentItem: WidgetViewport {
        id: viewport
        reserveScrollbarSpace: true
        implicitHeight: form.implicitHeight
        contentHeight: form.implicitHeight

        ColumnLayout {
            id: form
            width: viewport.viewportWidth
            spacing: metrics.smallSpacing

            Controls.Button {
                id: pairing
                Layout.fillWidth: true
                Layout.minimumHeight: Kirigami.Units.gridUnit * 2.5
                text: qsTr("Pair a Bluetooth controller")
                icon.name: "preferences-system-bluetooth"
                KeyNavigation.down: controller
                Keys.onReturnPressed: couch.activate("kde-bluetooth")
                onClicked: couch.activate("kde-bluetooth")
            }
            Controls.Button {
                id: controller
                Layout.fillWidth: true
                Layout.minimumHeight: pairing.Layout.minimumHeight
                text: qsTr("Test a game controller")
                icon.name: "input-gaming"
                KeyNavigation.up: pairing
                KeyNavigation.down: sound
                Keys.onReturnPressed: couch.activate("kde-controller")
                onClicked: couch.activate("kde-controller")
            }
            Controls.Button {
                id: sound
                Layout.fillWidth: true
                Layout.minimumHeight: pairing.Layout.minimumHeight
                text: qsTr("Choose an audio device")
                icon.name: "audio-volume-high"
                KeyNavigation.up: controller
                KeyNavigation.down: steam
                Keys.onReturnPressed: couch.activate("kde-audio")
                onClicked: couch.activate("kde-audio")
            }
            Controls.Button {
                id: steam
                Layout.fillWidth: true
                Layout.minimumHeight: pairing.Layout.minimumHeight
                Layout.topMargin: Kirigami.Units.smallSpacing
                highlighted: true
                text: couch.desktopActions.steamInstalled ? qsTr("Open Steam Big Picture") : qsTr("Find Steam in Discover")
                icon.name: "steam"
                KeyNavigation.up: sound
                Keys.onReturnPressed: activateSteam()
                onClicked: activateSteam()

                function activateSteam() {
                    couch.activate(couch.desktopActions.steamInstalled ? "steam-big-picture" : "discover");
                }
            }
            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: couch.desktopActions.steamInstalled
                    ? qsTr("To return to the desktop, open Steam’s Power menu and choose Exit Big Picture Mode. Before sign-in, choose Minimize Steam or Exit Steam.")
                    : qsTr("Install Steam, then reopen Couch mode.")
            }
            Controls.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                textFormat: Text.PlainText
                visible: couch.showFeedback && text !== ""
                text: couch.desktopActions.error
                color: Kirigami.Theme.negativeTextColor
            }
        }
    }
}
