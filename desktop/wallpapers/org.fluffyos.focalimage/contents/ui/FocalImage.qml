import QtQuick
import "crop.js" as Crop

Rectangle {
    id: frame

    property string imageUrl
    property int focusX: 50
    property int focusY: 50
    property int decodeLimit: 4096

    readonly property bool hasLocalImage: imageUrl.startsWith("file:///")
    readonly property bool customImageUnavailable: imageUrl !== ""
        && (!hasLocalImage || custom.status === Image.Error)

    clip: true
    color: "#080b14"

    component CropLayer: Image {
        readonly property real scaleToCover: Crop.coverScale(
            frame.width, frame.height, implicitWidth, implicitHeight)

        asynchronous: true
        autoTransform: true
        sourceSize: Qt.size(frame.decodeLimit, frame.decodeLimit)
        width: implicitWidth * scaleToCover
        height: implicitHeight * scaleToCover
        x: Crop.focalOffset(frame.width, width, frame.focusX)
        y: Crop.focalOffset(frame.height, height, frame.focusY)
        fillMode: Image.Stretch
    }

    CropLayer {
        source: !frame.hasLocalImage || custom.status !== Image.Ready
            ? "file:///usr/share/wallpapers/FluffyNeonCity/contents/images/1672x941.png" : ""
    }

    CropLayer {
        id: custom
        source: frame.hasLocalImage ? frame.imageUrl : ""
        visible: status === Image.Ready
    }
}
