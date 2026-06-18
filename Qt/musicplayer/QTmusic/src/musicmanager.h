#ifndef MUSICMANAGER_H
#define MUSICMANAGER_H

#include <QObject>
#include <QtMultimedia/QMediaPlayer>
#include <QtMultimedia/QAudioOutput>

class PlaylistModel;
class MetadataReader;

class MusicManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool isPlaying READ isPlaying NOTIFY isPlayingChanged)
    Q_PROPERTY(qint64 duration READ duration NOTIFY durationChanged)
    Q_PROPERTY(qint64 position READ position WRITE setPosition NOTIFY positionChanged)
    Q_PROPERTY(float volume READ volume WRITE setVolume NOTIFY volumeChanged)

public:
    explicit MusicManager(QObject *parent = nullptr);
    ~MusicManager();

    bool isPlaying() const;
    qint64 duration() const;
    qint64 position() const;
    void setPosition(qint64 position);
    float volume() const;
    void setVolume(float volume);

    Q_INVOKABLE void play();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void setSource(const QUrl &url);

    QMediaPlayer *player() const { return m_player; }

signals:
    void isPlayingChanged(bool isPlaying);
    void durationChanged(qint64 duration);
    void positionChanged(qint64 position);
    void volumeChanged(float volume);
    void mediaStatusChanged(QMediaPlayer::MediaStatus status);

private slots:
    void onPlayerStateChanged(QMediaPlayer::PlaybackState state);
    void onDurationChanged(qint64 duration);
    void onPositionChanged(qint64 position);
    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);

private:
    QMediaPlayer *m_player;
    QAudioOutput *m_audioOutput;
};

#endif // MUSICMANAGER_H