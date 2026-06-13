// Written by Wei Gong (open-src@qq.com) 2025-06-02
// Here are all app dialogs.

import QtQuick
import QtCore
import QtQuick.Controls
import QtQuick.Dialogs

Item {
    property alias fileOpen: _fileOpen
    property alias fileSave: _fileSave
    property alias failToSave: _failToSave
    property alias about: _about

    FileDialog {
        id: _fileOpen
        title: "Select some song files"
        currentFolder: StandardPaths.standardLocations
                       (StandardPaths.DocumentsLocation)[0]
        fileMode: FileDialog.OpenFiles
        nameFilters: [ "Audio files (*.mp3 *.wav *.ogg)" ]
    }

    FileDialog {
        id: _fileSave
        title: "Give a file name"
        modality: Qt.ApplicationModal
        currentFolder: StandardPaths.writableLocation
                       (StandardPaths.DocumentsLocation)
        fileMode: FileDialog.SaveFile
        nameFilters: [ "Audio files (*.mp3 *.wav *.ogg)" ]
    }

    MessageDialog{
        id:_failToSave
        modality: Qt.WindowModal
        buttons:MessageDialog.Ok
        text:"Fail to save the file!"
    }

    MessageDialog{
        id:_about
        modality: Qt.WindowModal
        buttons:MessageDialog.Ok
        text:"qml-app"
        informativeText: qsTr("qml-app is a free software, and you can download its source code from www.open-src.com")
        detailedText: "Copyright©2025 Wei Gong (open-src@qq.com)"
    }
}

