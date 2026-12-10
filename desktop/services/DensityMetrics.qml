import QtQuick
import org.kde.kirigami as Kirigami

QtObject {
    property string density: "comfortable"

    readonly property var choices: [
        {value: "compact", label: qsTr("Compact")},
        {value: "comfortable", label: qsTr("Comfortable")},
        {value: "spacious", label: qsTr("Spacious")}
    ]
    readonly property real multiplier: density === "compact" ? 0.65 : density === "spacious" ? 1.55 : 1
    readonly property int smallSpacing: Math.max(2, Math.round(Kirigami.Units.smallSpacing * multiplier))
    readonly property int largeSpacing: Math.max(4, Math.round(Kirigami.Units.largeSpacing * multiplier))
    readonly property int rowHeight: Math.round(Kirigami.Units.gridUnit
        * (density === "compact" ? 1.5 : density === "spacious" ? 2.4 : 1.8))

    function labelFor(value) {
        return choices.find(choice => choice.value === value)?.label ?? "";
    }
}
