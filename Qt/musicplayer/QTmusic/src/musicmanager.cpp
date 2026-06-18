#include "musicmanager.h"
#include <QDebug>

MusicManager::MusicManager(QObject *parent)
    : QObject(parent)
    , m_player(new QMediaPlayer(this))
    , m_audioOutput(new QAudioOutput(this))
{
    m_player->setAudioOutput(m_audioOutput);
    
    // 连接信号
    connect(m_player, &QMediaPlayer::playbackStateChanged,
            this, &MusicManager::onPlayerStateChanged);
    connect(m_player, &QMediaPlayer::durationChanged,
            this, &MusicManager::onDurationChanged);
    connect(m_player, &QMediaPlayer::positionChanged,
            this, &MusicManager::onPositionChanged);
    connect(m_player, &QMediaPlayer::mediaStatusChanged,
            this, &MusicManager::onMediaStatusChanged);
    
    qDebug() << "MusicManager initialized";
}

MusicManager::~MusicManager()
{
    stop();
}

bool MusicManager::isPlaying() const
{
    return m_player->playbackState() == QMediaPlayer::PlayingState;
}

qint64 MusicManager::duration() const
{
    return m_player->duration();
}

qint64 MusicManager::position() const
{
    return m_player->position();
}

void MusicManager::setPosition(qint64 position)
{
    if (m_player->isSeekable()) {
        m_player->setPosition(position);
    }
}

float MusicManager::volume() const
{
    return m_audioOutput->volume();
}

void MusicManager::setVolume(float volume)
{
    m_audioOutput->setVolume(volume);
    emit volumeChanged(volume);
}

void MusicManager::play()
{
    m_player->play();
}

void MusicManager::pause()
{
    m_player->pause();
}

void MusicManager::stop()
{
    m_player->stop();
}

void MusicManager::setSource(const QUrl &url)
{
    m_player->setSource(url);
}

void MusicManager::onPlayerStateChanged(QMediaPlayer::PlaybackState state)
{
    emit isPlayingChanged(state == QMediaPlayer::PlayingState);
}

void MusicManager::onDurationChanged(qint64 duration)
{
    emit durationChanged(duration);
}

void MusicManager::onPositionChanged(qint64 position)
{
    emit positionChanged(position);
}

void MusicManager::onMediaStatusChanged(QMediaPlayer::MediaStatus status)
{
    emit mediaStatusChanged(status);
}

#include "musicmanager.moc"
