import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: content
    
    ColumnLayout {
        anchors.fill: parent
        spacing: 0
        
        ListView {
            id: playlist
            Layout.fillWidth: true
            Layout.fillHeight: true
            model: musicManager.playlistModel
            delegate: ItemDelegate {
                width: playlist.width
                height: 60
                
                contentItem: ColumnLayout {
                    spacing: 4
                    
                    Label {
                        text: model.title || "未知歌曲"
                        font.pixelSize: 16
                        font.bold: true
                        elide: Text.ElideRight
                    }
                    
                    Label {
                        text: model.artist || "未知艺术家"
                        font.pixelSize: 12
                        color: "gray"
                        elide: Text.ElideRight
                    }
                }
                
                onClicked: {
                    musicManager.playIndex(index)
                }
            }
            
            ScrollBar.vertical: ScrollBar {}
        }
        
        Rectangle {
            Layout.fillWidth: true
            height: 120
            color: "#f0f0f0"
            
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 10
                spacing: 10
                
                Slider {
                    id: progressBar
                    Layout.fillWidth: true
                    from: 0
                    to: musicManager.duration
                    value: musicManager.position
                    enabled: musicManager.duration > 0
                    
                    onMoved: {
                        musicManager.seek(value)
                    }
                }
                
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 20
                    
                    Button {
                        text: "上一首"
                        enabled: musicManager.playlistModel.count > 0
                        onClicked: musicManager.previous()
                    }
                    
                    Button {
                        text: musicManager.isPlaying ? "暂停" : "播放"
                        enabled: musicManager.playlistModel.count > 0
                        onClicked: {
                            if (musicManager.isPlaying) {
                                musicManager.pause()
                            } else {
                                musicManager.play()
                            }
                        }
                    }
                    
                    Button {
                        text: "停止"
                        enabled: musicManager.isPlaying
                        onClicked: musicManager.stop()
                    }
                    
                    Button {
                        text: "下一首"
                        enabled: musicManager.playlistModel.count > 0
                        onClicked: musicManager.next()
                    }
                    
                    Item { Layout.fillWidth: true }
                    
                    RowLayout {
                        spacing: 10
                        
                        Label {
                            text: "音量:"
                        }
                        
                        Slider {
                            id: volumeSlider
                            from: 0
                            to: 100
                            value: musicManager.volume
                            onMoved: {
                                musicManager.setVolume(value)
                            }
                        }
                    }
                }
                
                Label {
                    Layout.fillWidth: true
                    text: {
                        var idx = musicManager.playlistModel.currentIndex
                        if (idx >= 0 && musicManager.playlistModel.count > 0) {
                            return musicManager.playlistModel.data(
                                musicManager.playlistModel.index(idx, 0),
                                257
                            ) || "未播放"
                        }
                        return "未播放"
                    }
                    font.pixelSize: 14
                    color: "#666"
                    elide: Text.ElideRight
                }
            }
        }
    }
}
