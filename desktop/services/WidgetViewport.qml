import QtQuick
import QtQuick.Controls as Controls

Flickable {
    id: viewport

    property bool reserveScrollbarSpace: false
    readonly property real viewportWidth: Math.max(0, width
        - (reserveScrollbarSpace || contentHeight > height ? scrollbar.implicitWidth : 0))

    clip: true
    contentWidth: viewportWidth
    boundsBehavior: Flickable.StopAtBounds
    flickableDirection: Flickable.VerticalFlick

    Controls.ScrollBar.vertical: Controls.ScrollBar {
        id: scrollbar
        policy: viewport.contentHeight > viewport.height ? Controls.ScrollBar.AlwaysOn : Controls.ScrollBar.AlwaysOff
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
