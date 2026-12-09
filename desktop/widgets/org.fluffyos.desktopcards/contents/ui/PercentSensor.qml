import QtQuick
import org.kde.ksysguard.sensors as Sensors

Sensors.Sensor {
    id: sensor

    readonly property var reading: expiry.running ? value : undefined
    property Timer expiry: Timer {
        interval: 7000
        repeat: false
    }

    updateRateLimit: 2000
    onValueChanged: {
        if (enabled && status === Sensors.Sensor.Ready
                && typeof value === "number" && Number.isFinite(value)
                && value >= 0 && value <= 100) {
            expiry.restart()
        } else {
            expiry.stop()
        }
    }
    onEnabledChanged: {
        if (!enabled) {
            expiry.stop()
        }
    }
}
