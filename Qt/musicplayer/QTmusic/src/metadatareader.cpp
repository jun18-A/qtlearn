#include "metadatareader.h"
#include <QDebug>

MetadataReader::MetadataReader(QObject *parent)
    : QObject(parent)
    , m_player(new QMediaPlayer(this))
    , m_audioOutput(new QAudioOutput(this))
{
    m_player->setAudioOutput(m_audioOutput);
    m_audioOutput->setMuted(true); // 静音，只读取元数据不播放
    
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
        
        QString title = m_player->metaData().value(QMediaMetaData::Title).toString();
        QString artist = m_player->metaData().value(QMediaMetaData::Artist).toString();
        QString album = m_player->metaData().value(QMediaMetaData::AlbumTitle).toString();
        qint64 duration = m_player->duration();
        
        // 如果元数据为空，使用文件名作为标题
        if (title.isEmpty()) {
            title = m_player->source().fileName().split('/').last();
        }
        
        emit metadataReady(title, artist, album, duration);
        
        // 读取完成后停止播放器
        m_player->stop();
    }
}

#include "metadatareader.moc"
