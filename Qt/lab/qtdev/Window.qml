// Written by Wei Gong (open-src@qq.com) 2025-06-02
// This is the application's main window

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtMultimedia
import "musicplayer.js" as Controller

ApplicationWindow {
    id: window
    width: 640
    height: 480
    visible: true

    menuBar: MenuBar {
        Menu {
            title: qsTr("File")
            MenuItem { action: actions.open }
            MenuItem { action: actions.save }
            MenuItem { action: actions.quit }
        }
        Menu {
            title: qsTr("Help")
            MenuItem { action: actions.about }
        }
    }

    header: ToolBar {
        RowLayout{
            ToolButton{ action: actions.open }
            ToolButton{ action: actions.save }
            ToolButton{ action: actions.quit }
        }
    }

    Actions{
        id:actions
        open.onTriggered: Controller.open();
        about.onTriggered: content.dialogs.about.open()
    }

    //Content Area
    Content {
        id:content
        anchors.fill: parent
    }
    Component.onCompleted: {
        Controller.initial();
    }
}
