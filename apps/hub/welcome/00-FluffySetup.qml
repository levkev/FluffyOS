import QtQuick
import QtQuick.Controls as Controls
import org.kde.plasma.welcome as Welcome

Welcome.Page {
    heading: "FluffyOS"
    description: ""

    Controls.Button {
        anchors.centerIn: parent
        text: "Fluffy Hub"
        icon.name: "org.fluffyos.Hub"
        onClicked: Welcome.Utils.runCommand("fluffy-hub --page setup")
    }
}
