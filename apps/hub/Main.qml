import QtQuick
import org.kde.kirigami as Kirigami

Kirigami.ApplicationWindow {
    id: window

    required property string baseName
    required property string architecture
    required property string qtVersion
    required property string displayPlatform

    title: qsTr("Fluffy Hub")
    width: 640
    height: 400
    visible: true

    pageStack.initialPage: Kirigami.Page {
        title: qsTr("System")

        Kirigami.FormLayout {
            anchors.left: parent.left
            anchors.right: parent.right

            Kirigami.SelectableLabel {
                Kirigami.FormData.label: qsTr("Operating system")
                text: window.baseName
            }

            Kirigami.SelectableLabel {
                Kirigami.FormData.label: qsTr("Architecture")
                text: window.architecture
            }

            Kirigami.SelectableLabel {
                Kirigami.FormData.label: qsTr("Qt version")
                text: window.qtVersion
            }

            Kirigami.SelectableLabel {
                Kirigami.FormData.label: qsTr("Qt display backend")
                text: window.displayPlatform
            }
        }
    }
}
