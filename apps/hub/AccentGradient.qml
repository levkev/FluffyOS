import QtQuick

Rectangle {
    id: strip

    required property var choice

    readonly property bool reversed: choice.gradient === "left" || choice.gradient === "up"

    color: choice.primary
    gradient: choice.gradient === "off" ? null : accentGradient

    property Gradient accentGradient: Gradient {
        orientation: strip.choice.gradient === "down" || strip.choice.gradient === "up"
            ? Gradient.Vertical : Gradient.Horizontal
        GradientStop {
            position: 0
            color: strip.reversed ? strip.choice.tertiary : strip.choice.primary
        }
        GradientStop { position: 0.5; color: strip.choice.secondary }
        GradientStop {
            position: 1
            color: strip.reversed ? strip.choice.primary : strip.choice.tertiary
        }
    }
}
