import QtQuick
import org.kde.plasma.plasmoid

WallpaperItem {
    id: wallpaper

    FocalImage {
        anchors.fill: parent
        imageUrl: wallpaper.configuration.ImageUrl
        focusX: wallpaper.configuration.FocusX
        focusY: wallpaper.configuration.FocusY
    }
}
