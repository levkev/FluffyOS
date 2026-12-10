import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

ColumnLayout {
    id: root
    required property var gaming
    property color textColor: Kirigami.Theme.textColor
    readonly property var status: gaming.state
    spacing: 4

    RowLayout {
        Layout.fillWidth: true
        Controls.Label {
            text: qsTr("Gaming mode")
            color: root.textColor
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
        }
        Controls.ComboBox {
            wheelEnabled: false
            model: [qsTr("Off"), qsTr("Auto"), qsTr("On")]
            currentIndex: typeof root.status.policy === "number" ? root.status.policy : -1
            enabled: root.gaming.serviceAvailable
            Accessible.name: qsTr("Gaming mode")
            onActivated: function(index) { root.gaming.setPolicy(index) }
        }
    }

    Controls.Label {
        Layout.fillWidth: true
        color: root.textColor
        wrapMode: Text.WordWrap
        visible: text.length > 0
        text: {
            if (root.gaming.error) {
                return root.gaming.error
            }
            if (!root.gaming.serviceAvailable) {
                return qsTr("Checking gaming mode…")
            }
            const current = root.status
            const policy = current.policy === 2 ? qsTr("Manual hold")
                : current.policy === 0 ? qsTr("Off")
                : current.tracked < 0 ? qsTr("Game sessions unavailable")
                : current.tracked > 0 ? qsTr("%n tracked game(s)", "", current.tracked)
                : qsTr("Waiting for a tracked game")
            const service = !current.available ? qsTr("GameMode unavailable")
                : current.actionFailed ? qsTr("GameMode request failed")
                : current.owned && current.external ? qsTr("GameMode active · FluffyOS and another app")
                : current.owned && !current.externalKnown ? qsTr("FluffyOS request active · other apps unknown")
                : current.owned ? qsTr("GameMode active · FluffyOS")
                : current.external ? qsTr("GameMode active · another app")
                : qsTr("GameMode inactive")
            return policy + "\n" + service
        }
    }

    Controls.Button {
        visible: !root.gaming.serviceAvailable && root.gaming.error.length > 0
        text: qsTr("Retry")
        onClicked: root.gaming.refresh()
    }
}
