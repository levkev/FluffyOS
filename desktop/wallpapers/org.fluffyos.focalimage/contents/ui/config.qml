import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import FluffyOS.Desktop 1.0

ColumnLayout {
    id: settings

    property var configDialog
    property var wallpaperConfiguration

    property string cfg_ImageUrl
    property alias cfg_FocusX: horizontal.value
    property alias cfg_FocusY: vertical.value

    readonly property real screenAspect: Screen.height > 0 ? Screen.width / Screen.height : 16 / 9

    FileDialog {
        id: picker
        title: qsTr("Choose a wallpaper image")
        nameFilters: [qsTr("Images (*.png *.jpg *.jpeg *.webp)")]
        onAccepted: settings.cfg_ImageUrl = selectedFile.toString()
    }

    FocalImage {
        id: preview
        Layout.alignment: Qt.AlignHCenter
        Layout.preferredWidth: Math.min(settings.width, Kirigami.Units.gridUnit * 24)
        Layout.preferredHeight: Layout.preferredWidth / settings.screenAspect
        decodeLimit: 768
        imageUrl: settings.cfg_ImageUrl
        focusX: horizontal.value
        focusY: vertical.value
    }

    Controls.Label {
        Layout.fillWidth: true
        elide: Text.ElideMiddle
        text: settings.cfg_ImageUrl === "" ? qsTr("Fluffy Neon City")
            : settings.cfg_ImageUrl.split("/").pop()
    }

    Flow {
        Layout.fillWidth: true
        spacing: Kirigami.Units.smallSpacing
        Controls.Button {
            text: qsTr("Choose image…")
            onClicked: picker.open()
        }
        Controls.Button {
            text: qsTr("Use Fluffy Neon City")
            enabled: settings.cfg_ImageUrl !== ""
            onClicked: settings.cfg_ImageUrl = ""
        }
        Controls.Button {
            text: qsTr("Center focal point")
            enabled: horizontal.value !== 50 || vertical.value !== 50
            onClicked: {
                horizontal.value = 50;
                vertical.value = 50;
            }
        }
    }

    RowLayout {
        Layout.fillWidth: true
        Controls.Label { text: qsTr("Horizontal focus") }
        Controls.Slider {
            id: horizontal
            Accessible.name: qsTr("Horizontal focus")
            Layout.fillWidth: true
            from: 0
            to: 100
            value: 50
            stepSize: 1
            snapMode: Controls.Slider.SnapAlways
        }
        Controls.Label { text: qsTr("%1%").arg(horizontal.value) }
    }

    RowLayout {
        Layout.fillWidth: true
        Controls.Label { text: qsTr("Vertical focus") }
        Controls.Slider {
            id: vertical
            Accessible.name: qsTr("Vertical focus")
            Layout.fillWidth: true
            from: 0
            to: 100
            value: 50
            stepSize: 1
            snapMode: Controls.Slider.SnapAlways
        }
        Controls.Label { text: qsTr("%1%").arg(vertical.value) }
    }

    Controls.Label {
        Layout.fillWidth: true
        wrapMode: Text.WordWrap
        text: preview.customImageUnavailable
            ? qsTr("This image is unavailable. The desktop will show Fluffy Neon City.")
            : qsTr("The crop follows the selected point as the display changes shape.")
    }
}
