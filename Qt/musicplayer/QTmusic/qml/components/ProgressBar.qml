import QtQuick 6.0
import QtQuick.Controls 6.0

Slider {
    from: 0
    to: 100
    value: 0
    onValueChanged: console.log("Seek to", value)
}
