import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import QtQuick.Shapes
import org.kde.kirigami as Kirigami

ColumnLayout {
    id: metric
    required property string title
    property var percent
    readonly property bool available: typeof percent === "number"

    spacing: Kirigami.Units.smallSpacing

    Item {
        Layout.alignment: Qt.AlignHCenter
        implicitWidth: 57
        implicitHeight: 57

        Shape {
            anchors.fill: parent

            ShapePath {
                fillColor: "transparent"
                strokeWidth: 3
                strokeColor: Qt.alpha(Kirigami.Theme.textColor, 0.24)
                PathAngleArc {
                    centerX: 28.5
                    centerY: 28.5
                    radiusX: 24
                    radiusY: 24
                    startAngle: -90
                    sweepAngle: 360
                }
            }
            ShapePath {
                fillColor: "transparent"
                strokeWidth: 3
                strokeColor: Kirigami.Theme.highlightColor
                capStyle: ShapePath.RoundCap
                PathAngleArc {
                    centerX: 28.5
                    centerY: 28.5
                    radiusX: 24
                    radiusY: 24
                    startAngle: -90
                    sweepAngle: metric.available ? 3.6 * metric.percent : 0
                }
            }
        }

        Controls.Label {
            anchors.centerIn: parent
            text: metric.available ? qsTr("%1%").arg(Math.round(metric.percent)) : "\u2014"
            Accessible.name: metric.available ? qsTr("%1: %2").arg(metric.title).arg(text)
                : qsTr("%1 unavailable").arg(metric.title)
        }
    }

    Controls.Label {
        Layout.alignment: Qt.AlignHCenter
        text: metric.title
    }
}
