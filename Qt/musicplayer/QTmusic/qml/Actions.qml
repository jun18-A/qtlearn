import QtQuick
import QtQuick.Controls

Item {
    property alias openAction: _openAction
    property alias quitAction: _quitAction
    property alias aboutAction: _aboutAction

    Action {
        id: _openAction
        text: qsTr("打开")
        shortcut: StandardKey.Open
    }

    Action {
        id: _quitAction
        text: qsTr("退出")
        shortcut: StandardKey.Quit
    }

    Action {
        id: _aboutAction
        text: qsTr("关于")
    }
}
