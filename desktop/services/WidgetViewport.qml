import QtQuick
import QtQuick.Controls as Controls

Flickable {
    id: viewport

    property bool reserveScrollbarSpace: false
    property bool keyboardScrolling: false
    readonly property real viewportWidth: Math.max(0, width
        - (reserveScrollbarSpace || contentHeight > height ? scrollbar.implicitWidth : 0))

    clip: true
    contentWidth: viewportWidth
    boundsBehavior: Flickable.StopAtBounds
    flickableDirection: Flickable.VerticalFlick
    activeFocusOnTab: keyboardScrolling && contentHeight > height
    Keys.onPressed: event => {
        if (keyboardScrolling && !(event.modifiers & Qt.ShiftModifier)) {
            event.accepted = scrollByKey(event.key);
        }
    }

    Controls.ScrollBar.vertical: Controls.ScrollBar {
        id: scrollbar
        policy: viewport.contentHeight > viewport.height ? Controls.ScrollBar.AlwaysOn : Controls.ScrollBar.AlwaysOff
    }

    SystemPalette { id: colours }
    Rectangle {
        parent: viewport
        anchors.fill: parent
        z: 1
        visible: viewport.keyboardScrolling && viewport.activeFocus
        color: "transparent"
        border.color: colours.highlight
        border.width: 2
        Accessible.ignored: true
    }

    function scrollByKey(key) {
        const last = Math.max(0, contentHeight - height);
        switch (key) {
        case Qt.Key_PageUp:
            contentY = Math.max(0, contentY - height);
            break;
        case Qt.Key_PageDown:
            contentY = Math.min(last, contentY + height);
            break;
        case Qt.Key_Home:
            contentY = 0;
            break;
        case Qt.Key_End:
            contentY = last;
            break;
        default:
            return false;
        }
        return true;
    }

    function revealFocus() {
        if (height <= 0 || contentHeight <= height) {
            contentY = 0;
            return;
        }
        const focused = Window.window?.activeFocusItem;
        let ancestor = focused;
        while (ancestor && ancestor !== contentItem) {
            ancestor = ancestor.parent;
        }
        if (!ancestor || !focused) {
            return;
        }

        const top = focused.mapToItem(contentItem, 0, 0).y;
        const bottom = focused.mapToItem(contentItem, 0, focused.height).y;
        const lastPosition = Math.max(0, contentHeight - height);
        if (top < contentY || focused.height >= height) {
            contentY = Math.max(0, Math.min(lastPosition, top));
        } else if (bottom > contentY + height) {
            contentY = Math.min(lastPosition, bottom - height);
        }
    }

    onHeightChanged: Qt.callLater(revealFocus)
    onContentHeightChanged: Qt.callLater(revealFocus)

    Connections {
        target: viewport.Window.window
        function onActiveFocusItemChanged() {
            Qt.callLater(viewport.revealFocus);
        }
    }
}
