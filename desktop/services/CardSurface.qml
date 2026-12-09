import QtQuick
import org.kde.kirigami as Kirigami

Rectangle {
    property color accent: Kirigami.Theme.highlightColor
    property bool translucent: true

    radius: Kirigami.Units.largeSpacing
    color: Qt.alpha(Kirigami.Theme.backgroundColor, translucent ? 0.89 : 1.0)
    border.color: Qt.alpha(accent, 0.7)
}
