// Written by Wei Gong (open-src@qq.com) 2025-06-02
// This is the app's content UI object.

import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtMultimedia

// Content's root item may be other QML types, such as Rectangle, ListView, and ScrollView, etc.
Item {
    id:content
    anchors.fill: parent

    property alias dialogs: _dialogs
    property alias player: _player
    property alias songMetaData: _meteData

    TextField{
        id:_meteData
        property url songUrl
        TapHandler{
            onTapped:{
                player.play()
            }
        }
    }

    Dialogs{
        id:_dialogs
        fileOpen.onRejected: {
            return;
        }
        // fileOpen is a group property
        fileOpen{
            onAccepted: {
                let filePath = fileOpen.selectedFile;
                player.source = filePath; //触发player加载mp3文件，然后读取元数据
                songMetaData.songUrl=filePath; //添加mp3文件路径到元数据对象中
                console.log("Mp3 path: ",songMetaData.songUrl)
            }
        }
    }

    // ContentItem may or may not be required, depending on the situation.
    Player{
        id:_player
        // 下面的信号处理器采用MediaPlayer解析元数据，这种方式简单，但比较低效。
        // 更优的方案是：使用TagLib C++库，然后集成到QML中使用，可以自己尝试
        onMediaStatusChanged: {
            if (player.mediaStatus === MediaPlayer.LoadedMedia) {
                console.log("Audio loaded successfully")
                songMetaData.text = metaData.value("Title")
            } else if (player.mediaStatus === MediaPlayer.InvalidMedia) {
                console.log("Failed to load audio:", errorString)
            }
        }
    }
}
