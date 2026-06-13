import QtQuick 6.0
import QtQuick.Controls 6.0

Rectangle {
    color: "#2c3e50"
    ListView {
        anchors.fill: parent
        anchors.margins: 10
        model: ListModel {
            ListElement { title: "Demo Song 1"; artist: "Artist A" }
            ListElement { title: "Demo Song 2"; artist: "Artist B" }
        }
        delegate: Item {
            width: parent.width
            height: 40
            Row {
                Text { text: title; width: 200; color: "white" }
                Text { text: artist; color: "lightgray" }
            }
        }
    }
}
