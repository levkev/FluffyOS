import QtQuick
import QtQuick.Controls as Controls

Controls.Slider {
    required property Flickable viewport
    wheelEnabled: false
    stepSize: 1
    snapMode: Controls.Slider.SnapAlways

    // KDE's desktop style handles wheel input even with wheelEnabled off.
    // Keep pointer presses and keyboard adjustment on the native slider.
    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.NoButton
        onWheel: event => {
            const pixels = event.pixelDelta.y || event.angleDelta.y / 120
                * Qt.styleHints.wheelScrollLines * parent.font.pixelSize;
            const view = parent.viewport;
            view.cancelFlick();
            view.contentY = Math.max(0, Math.min(view.contentHeight - view.height, view.contentY - pixels));
        }
    }
}
