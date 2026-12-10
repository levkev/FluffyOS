import QtQuick
import org.kde.kirigami as Kirigami

Rectangle {
    property color accent: Kirigami.Theme.highlightColor
    required property var choice
    required property var appearance
    readonly property color foreground: choice.cardForeground ?? Kirigami.Theme.textColor
    readonly property var textStyle: appearance.cardTextStyle(foreground, color)
    readonly property var darkTints: ({ice: "#101c33", plum: "#2a192c", graphite: "#14171c", forest: "#12291e"})
    readonly property var lightTints: ({ice: "#dceaf5", plum: "#f2ddeb", graphite: "#e1e5eb", forest: "#dceedd"})
    readonly property bool useDarkTint: darkTints[choice.cardTint] !== undefined
        && foreground.r > 0.75 && foreground.g > 0.75 && foreground.b > 0.75
    readonly property color baseColor: choice.cardBackground !== undefined
        ? (lightTints[choice.cardTint] ?? choice.cardBackground)
        : (useDarkTint ? darkTints[choice.cardTint] : Kirigami.Theme.backgroundColor)
    readonly property int minimumOpacity: useDarkTint ? 90 : 82

    radius: choice.cardRadius
    color: Qt.alpha(baseColor, choice.material === "solid" ? 1.0 : Math.max(minimumOpacity, choice.cardOpacity) / 100)
    border.color: Qt.alpha(accent, 0.7)
}
