#ifndef MUSICMANAGER_H
#define MUSICMANAGER_H

#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QUrl>

class PlaylistModel;

class MusicManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool isPlaying READ isPlaying NOTIFY isPlayingChanged)
    Q_PROPERTY(qint64 duration READ duration NOTIFY durationChanged)
    Q_PROPERTY(qint64 position READ position WRITE setPosition NOTIFY positionChanged)
    Q_PROPERTY(float volume READ volume WRITE setVolume NOTIFY volumeChanged)
    Q_PROPERTY(PlaylistModel* playlistModel READ playlistModel CONSTANT)

public:
    explicit MusicManager(QObject *parent = nullptr);
    ~MusicManager();

    bool isPlaying() const;
    qint64 duration() const;
    qint64 position() const;
    void setPosition(qint64 position);
    float volume() const;
    void setVolume(float volume);
    PlaylistModel* playlistModel() const;

    Q_INVOKABLE void play();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void setSource(const QUrl &url);
    Q_INVOKABLE void playIndex(int index);
    Q_INVOKABLE void next();
    Q_INVOKABLE void previous();
    Q_INVOKABLE void seek(qint64 position);

signals:
    void isPlayingChanged(bool isPlaying);
    void durationChanged(qint64 duration);
    void positionChanged(qint64 position);
    void volumeChanged(float volume);

private slots:
    void onPlayerStateChanged(QMediaPlayer::PlaybackState state);
    void onDurationChanged(qint64 duration);
    void onPositionChanged(qint64 position);
    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);

private:
    void playCurrentIndex();

    QMediaPlayer *m_player;
    QAudioOutput *m_audioOutput;
    PlaylistModel *m_playlistModel;
    int m_currentIndex;
};

#endif // MUSICMANAGER_H
