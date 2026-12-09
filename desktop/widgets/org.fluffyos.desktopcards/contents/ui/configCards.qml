import QtQuick
import QtQuick.Controls as Controls
import org.kde.kirigami as Kirigami

Kirigami.FormLayout {
    id: page

    property string title
    property bool cfg_showSystemDefault: true
    property bool cfg_showGamesDefault: true
    property bool cfg_showHelpDefault: true
    property string cfg_orderDefault: "system,games,help"

    property alias cfg_showSystem: system.checked
    property alias cfg_showGames: games.checked
    property alias cfg_showHelp: help.checked
    property string cfg_order: "system,games,help"

    Controls.CheckBox {
        id: system
        Kirigami.FormData.label: qsTr("Visible cards")
        text: qsTr("System")
    }
    Controls.CheckBox {
        id: games
        text: qsTr("Game Library")
    }
    Controls.CheckBox {
        id: help
        text: qsTr("Fluffy Assistant")
    }
    Controls.ComboBox {
        Kirigami.FormData.label: qsTr("Order")
        textRole: "label"
        valueRole: "order"
        model: [
            {label: qsTr("System, Games, Assistant"), order: "system,games,help"},
            {label: qsTr("System, Assistant, Games"), order: "system,help,games"},
            {label: qsTr("Games, System, Assistant"), order: "games,system,help"},
            {label: qsTr("Games, Assistant, System"), order: "games,help,system"},
            {label: qsTr("Assistant, System, Games"), order: "help,system,games"},
            {label: qsTr("Assistant, Games, System"), order: "help,games,system"}
        ]
        currentIndex: Math.max(0, indexOfValue(page.cfg_order))
        onActivated: index => page.cfg_order = valueAt(index)
    }
}
