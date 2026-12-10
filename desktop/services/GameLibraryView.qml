import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

ColumnLayout {
    id: root
    required property var library
    property bool compact: false
    property string density: "comfortable"
    property color textColor: Kirigami.Theme.textColor
    spacing: metrics.smallSpacing

    DensityMetrics {
        id: metrics
        density: root.density
    }

    readonly property var shownGames: {
        const text = compact ? "" : search.text.trim().toLocaleLowerCase()
        const mode = compact ? 0 : filter.currentIndex
        const games = library.entries.filter(game =>
            (!text || game.title.toLocaleLowerCase().includes(text))
            && (mode !== 1 || game.favorite)
            && (mode !== 2 || game.recent >= 0))
        if (mode === 2) {
            games.sort((first, second) => first.recent - second.recent)
        } else if (compact) {
            games.sort((first, second) => Number(second.favorite) - Number(first.favorite)
                || first.title.localeCompare(second.title))
        }
        return compact ? games.slice(0, 2) : games
    }

    Controls.TextField {
        id: search
        visible: !root.compact
        placeholderText: qsTr("Search installed games")
        Accessible.name: placeholderText
        Layout.fillWidth: true
        Layout.minimumHeight: metrics.rowHeight
    }

    Flow {
        visible: !root.compact
        Layout.fillWidth: true
        spacing: metrics.smallSpacing
        Controls.ComboBox {
            id: filter
            model: [qsTr("All installed"), qsTr("Favorites"), qsTr("Recent")]
            Accessible.name: qsTr("Filter games")
            height: Math.max(implicitHeight, metrics.rowHeight)
        }
        Controls.Button {
            text: qsTr("Refresh")
            enabled: !root.library.scanning
            height: Math.max(implicitHeight, metrics.rowHeight)
            onClicked: root.library.refresh()
        }
    }

    Controls.Label {
        visible: root.library.scanning || root.shownGames.length === 0
        color: root.textColor
        Layout.fillWidth: true
        wrapMode: Text.WordWrap
        text: root.library.scanning ? qsTr("Checking installed games…")
            : !root.library.ready ? qsTr("Game library unavailable")
            : root.library.entries.length === 0 ? qsTr("No installed games found")
            : qsTr("No matching games")
    }

    Repeater {
        model: root.shownGames

        GridLayout {
            required property var modelData
            id: row
            Layout.fillWidth: true
            columns: root.compact ? 3 : 2
            columnSpacing: metrics.smallSpacing
            rowSpacing: metrics.smallSpacing
            Kirigami.Icon {
                source: row.modelData.icon
                Layout.preferredWidth: root.compact ? 22 : 32
                Layout.preferredHeight: Layout.preferredWidth
            }
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 0
                Controls.Label {
                    Layout.fillWidth: true
                    color: root.textColor
                    elide: root.compact ? Text.ElideRight : Text.ElideNone
                    wrapMode: root.compact ? Text.NoWrap : Text.Wrap
                    textFormat: Text.PlainText
                    text: row.modelData.title
                }
                Controls.Label {
                    visible: !root.compact
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    text: row.modelData.provider === "steam" ? qsTr("Steam") : qsTr("Desktop application")
                }
            }
            Flow {
                Layout.columnSpan: root.compact ? 1 : 2
                Layout.fillWidth: !root.compact
                Layout.minimumWidth: root.compact ? play.implicitWidth : 0
                Layout.preferredWidth: root.compact ? play.implicitWidth : root.width
                Layout.maximumWidth: Layout.preferredWidth
                spacing: metrics.smallSpacing
                Controls.Button {
                    visible: !root.compact
                    height: Math.max(implicitHeight, metrics.rowHeight)
                    text: row.modelData.favorite ? qsTr("Remove favorite") : qsTr("Favorite")
                    Accessible.name: row.modelData.favorite ? qsTr("Remove %1 from favorites").arg(row.modelData.title)
                        : qsTr("Add %1 to favorites").arg(row.modelData.title)
                    onClicked: root.library.setFavorite(row.modelData.id, !row.modelData.favorite)
                }
                Controls.Button {
                    id: play
                    height: Math.max(implicitHeight, metrics.rowHeight)
                    text: !root.compact && row.modelData.provider === "steam" ? qsTr("Open in Steam") : qsTr("Play")
                    Accessible.name: qsTr("Play %1").arg(row.modelData.title)
                    onClicked: root.library.launch(row.modelData.id)
                }
            }
        }
    }

    Controls.Label {
        visible: root.library.message.length > 0
        color: root.textColor
        Layout.fillWidth: true
        wrapMode: Text.WordWrap
        text: root.library.message
    }
    Controls.Label {
        visible: !root.compact && root.library.ready && !root.library.steamReadable
        Layout.fillWidth: true
        wrapMode: Text.WordWrap
        text: qsTr("Steam library unavailable. Open Steam to finish setup.")
    }
}
