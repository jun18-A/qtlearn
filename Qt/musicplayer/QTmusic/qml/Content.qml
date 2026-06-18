import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: content
    
    property alias player: player
    property alias playlist: playlist
    
    ColumnLayout {
        anchors.fill: parent
        spacing: 0
        
        // 播放列表区域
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
        
        // 控制栏
        Rectangle {
            Layout.fillWidth: true
            height: 120
            color: "#f0f0f0"
            
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 10
                spacing: 10
                
                // 进度条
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
                
                // 控制按钮
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 20
                    
                    Button {
                        text: "上一首"
                        enabled: musicManager.canGoPrevious
                        onClicked: musicManager.previous()
                    }
                    
                    Button {
                        text: musicManager.isPlaying ? "暂停" : "播放"
                        enabled: musicManager.canPlay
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
                        enabled: musicManager.canGoNext
                        onClicked: musicManager.next()
                    }
                    
                    Item { Layout.fillWidth: true }
                    
                    // 音量控制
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
                
                // 当前播放信息
                Label {
                    Layout.fillWidth: true
                    text: musicManager.currentSongTitle || "未播放"
                    font.pixelSize: 14
                    color: "#666"
                    elide: Text.ElideRight
                }
            }
        }
    }
    
    // 隐藏的播放器
    Player {
        id: player
        visible: false
    }
}
