import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.plasmoid

PlasmoidItem {
    Plasmoid.backgroundHints: PlasmaCore.Types.NoBackground
    implicitWidth: 218
    implicitHeight: 64

    RowLayout {
        visible: String(Plasmoid.configuration.layoutHidden) !== "true"
        anchors.fill: parent
        anchors.margins: Kirigami.Units.smallSpacing
        spacing: Kirigami.Units.largeSpacing

        Rectangle {
            Layout.preferredWidth: 56
            Layout.preferredHeight: 56
            Layout.maximumHeight: parent.height
            radius: 12
            color: "#080b14"
            clip: true

            Image {
                anchors.fill: parent
                anchors.margins: 4
                source: Qt.resolvedUrl("../images/FluffyOS.png")
                sourceClipRect: Qt.rect(280, 55, 1040, 915)
                fillMode: Image.PreserveAspectFit
                asynchronous: true
            }
        }
        Controls.Label {
            Layout.fillWidth: true
            text: qsTr("FluffyOS")
            color: "#f7f4ff"
            style: Text.Outline
            styleColor: "#080b14"
            font.pointSize: 21
            font.bold: true
            elide: Text.ElideRight
        }
    }
}
