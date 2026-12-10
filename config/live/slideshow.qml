import QtQuick 2.0
import calamares.slideshow 1.0

Presentation {
    Slide {
        Image {
            anchors.centerIn: parent
            width: parent.masterWidth * 0.8
            height: parent.masterHeight * 0.8
            fillMode: Image.PreserveAspectFit
            source: "logo.png"
        }
    }
}
