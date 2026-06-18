import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs

Item {
    property alias fileOpenDialog: _fileOpenDialog
    property alias aboutDialog: _aboutDialog

    FileDialog {
        id: _fileOpenDialog
        title: "选择音频文件"
        fileMode: FileDialog.OpenFiles
        nameFilters: ["音频文件 (*.mp3 *.wav *.ogg *.flac)", "所有文件 (*)"]
    }

    Dialog {
        id: _aboutDialog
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
}
