#include "metadatareader.h"
#include <QDebug>

MetadataReader::MetadataReader(QObject *parent)
    : QObject(parent)
    , m_player(new QMediaPlayer(this))
    , m_audioOutput(new QAudioOutput(this))
{
    m_player->setAudioOutput(m_audioOutput);
    m_audioOutput->setMuted(true);
    
    connect(m_player, &QMediaPlayer::mediaStatusChanged,
            this, &MetadataReader::onMediaStatusChanged);
    
    qDebug() << "MetadataReader initialized";
}

MetadataReader::~MetadataReader()
{
}

void MetadataReader::readMetadata(const QUrl &url)
{
    m_player->setSource(url);
}

void MetadataReader::onMediaStatusChanged(QMediaPlayer::MediaStatus status)
{
    if (status == QMediaPlayer::LoadedMedia || 
        status == QMediaPlayer::BufferedMedia ||
        status == QMediaPlayer::StalledMedia) {
        
        QMediaMetaData metaData = m_player->metaData();
        QString title = metaData.value(QMediaMetaData::Title).toString();
        QString artist = metaData.value(QMediaMetaData::ContributingArtist).toString();
        QString album = metaData.value(QMediaMetaData::AlbumTitle).toString();
        qint64 duration = m_player->duration();
        
        if (title.isEmpty()) {
            title = m_player->source().fileName().split('/').last();
        }
        
        emit metadataReady(title, artist, album, duration);
        
        m_player->stop();
    }
}
