import QtQuick
import org.kde.ksysguard.sensors as Sensors

Sensors.Sensor {
    id: sensor

    readonly property var reading: fresh ? value : undefined
    property bool fresh: false
    property Timer expiry: Timer {
        interval: 7000
        repeat: false
        onTriggered: sensor.fresh = false
    }

    updateRateLimit: 2000
    onValueChanged: {
        if (enabled && status === Sensors.Sensor.Ready
                && typeof value === "number" && Number.isFinite(value)
                && value >= 0 && value <= 100) {
            fresh = true
            expiry.restart()
        } else {
            fresh = false
            expiry.stop()
        }
    }
    onEnabledChanged: {
        if (!enabled) {
            fresh = false
            expiry.stop()
        }
    }
}
