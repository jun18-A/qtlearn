import QtQuick 6.0
import QtQuick.Controls 6.0

Rectangle {
    height: 50
    color: "#34495e"
    Row {
        anchors.centerIn: parent
        spacing: 10
        Button { text: "Play"; onClicked: console.log("Play clicked") }
        Button { text: "Pause"; onClicked: console.log("Pause clicked") }
        Button { text: "Next"; onClicked: console.log("Next clicked") }
        Button { text: "Prev"; onClicked: console.log("Prev clicked") }
    }
}
