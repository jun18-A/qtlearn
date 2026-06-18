import QtQuick
import QtMultimedia

MediaPlayer {
    id: player
    
    audioOutput: AudioOutput {
        id: audioOutput
    }
    
    onMediaStatusChanged: function(status) {
        if (status === MediaPlayer.LoadedMedia) {
            musicManager.onMediaLoaded()
        }
    }
}
