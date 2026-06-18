import QtQuick
import QtMultimedia

Item {
    id: playerContainer
    
    MediaPlayer {
        id: player
        
        audioOutput: AudioOutput {
            id: audioOutput
        }
    }
}
