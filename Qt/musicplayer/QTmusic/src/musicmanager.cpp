#include "musicmanager.h"
#include "playlistmodel.h"
#include <QDebug>

MusicManager::MusicManager(QObject *parent)
    : QObject(parent)
    , m_player(new QMediaPlayer(this))
    , m_audioOutput(new QAudioOutput(this))
    , m_playlistModel(new PlaylistModel(this))
    , m_currentIndex(-1)
{
    m_player->setAudioOutput(m_audioOutput);
    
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

PlaylistModel* MusicManager::playlistModel() const
{
    return m_playlistModel;
}

void MusicManager::play()
{
    if (m_currentIndex < 0 && m_playlistModel->count() > 0) {
        playIndex(0);
    } else {
        m_player->play();
    }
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

void MusicManager::playIndex(int index)
{
    if (index < 0 || index >= m_playlistModel->count()) {
        return;
    }
    
    m_currentIndex = index;
    m_playlistModel->setCurrentIndex(index);
    QUrl url = m_playlistModel->getUrl(index);
    m_player->setSource(url);
    m_player->play();
}

void MusicManager::next()
{
    int nextIndex = m_currentIndex + 1;
    if (nextIndex >= m_playlistModel->count()) {
        nextIndex = 0;
    }
    playIndex(nextIndex);
}

void MusicManager::previous()
{
    int prevIndex = m_currentIndex - 1;
    if (prevIndex < 0) {
        prevIndex = m_playlistModel->count() - 1;
    }
    playIndex(prevIndex);
}

void MusicManager::seek(qint64 position)
{
    setPosition(position);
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
    if (status == QMediaPlayer::EndOfMedia) {
        next();
    }
}

void MusicManager::playCurrentIndex()
{
    if (m_currentIndex >= 0 && m_currentIndex < m_playlistModel->count()) {
        QUrl url = m_playlistModel->getUrl(m_currentIndex);
        m_player->setSource(url);
        m_player->play();
    }
}
