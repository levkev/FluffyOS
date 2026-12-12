import QtQuick
import "crop.js" as Crop

Rectangle {
    id: frame

    property string imageUrl
    property string placement: "fill"
    property real centreScale: 1
    property int focusX: 50
    property int focusY: 50
    property int decodeLimit: 4096

    readonly property bool hasLocalImage: imageUrl.startsWith("file:///")
    readonly property bool customImageUnavailable: imageUrl !== ""
        && (!hasLocalImage || custom.status === Image.Error)

    clip: true
    color: "#080b14"

    component CropLayer: Image {
        readonly property real imageScale: Crop.imageScale(
            frame.width, frame.height, implicitWidth, implicitHeight, frame.placement, frame.centreScale)

        asynchronous: true
        autoTransform: true
        // Centre previews need the same decode limit as the wallpaper itself.
        sourceSize: frame.placement === "centre" ? Qt.size(4096, 4096)
                                                : Qt.size(frame.decodeLimit, frame.decodeLimit)
        width: implicitWidth * imageScale
        height: implicitHeight * imageScale
        x: Crop.imageOffset(frame.width, width, frame.focusX, frame.placement)
        y: Crop.imageOffset(frame.height, height, frame.focusY, frame.placement)
        fillMode: Image.Stretch
    }

    CropLayer {
        source: frame.visible && (!frame.hasLocalImage || custom.status !== Image.Ready)
            ? "file:///usr/share/wallpapers/FluffyNeonCity/contents/images/1672x941.png" : ""
    }

    CropLayer {
        id: custom
        source: frame.hasLocalImage ? frame.imageUrl : ""
        visible: status === Image.Ready
    }
}
