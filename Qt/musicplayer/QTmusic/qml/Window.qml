import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

ApplicationWindow {
    id: window
    width: 800
    height: 600
    visible: true
    title: "音乐播放器"

    menuBar: MenuBar {
        Menu {
            title: qsTr("文件")
            Action {
                text: qsTr("打开")
                shortcut: StandardKey.Open
                onTriggered: fileDialog.open()
            }
            Action {
                text: qsTr("退出")
                shortcut: StandardKey.Quit
                onTriggered: Qt.quit()
            }
        }
        Menu {
            title: qsTr("帮助")
            Action {
                text: qsTr("关于")
                onTriggered: aboutDialog.open()
            }
        }
    }

    Content {
        id: content
        anchors.fill: parent
    }

    Dialog {
        id: aboutDialog
        title: "关于"
        standardButtons: Dialog.Ok
        anchors.centerIn: parent
        width: 400
        
        Column {
            spacing: 10
            Label {
                text: "音乐播放器"
                font.pixelSize: 20
                font.bold: true
            }
            Label {
                text: "版本 1.0"
            }
            Label {
                text: "基于 Qt 6.11 开发"
            }
        }
    }

    FileDialog {
        id: fileDialog
        title: "选择音频文件"
        fileMode: FileDialog.OpenFiles
        nameFilters: ["音频文件 (*.mp3 *.wav *.ogg *.flac)", "所有文件 (*)"]
        onAccepted: {
            for (let i = 0; i < selectedFiles.length; i++) {
                var url = selectedFiles[i]
                metadataReader.readMetadata(url)
            }
        }
    }

    Connections {
        target: metadataReader
        function onMetadataReady(title, artist, album, duration) {
            musicManager.playlistModel.addSong(
                fileDialog.selectedFiles[0],
                title,
                artist,
                album,
                duration
            )
        }
    }
}
