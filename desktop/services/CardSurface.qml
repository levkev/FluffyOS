import QtQuick
import org.kde.kirigami as Kirigami

Rectangle {
    property color accent: Kirigami.Theme.highlightColor
    required property var choice

    radius: choice.cardRadius
    color: Qt.alpha(Kirigami.Theme.backgroundColor, choice.material === "solid" ? 1.0 : choice.cardOpacity / 100)
    border.color: Qt.alpha(accent, 0.7)
}
