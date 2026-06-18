#ifndef METADATAREADER_H
#define METADATAREADER_H

#include <QObject>
#include <QtMultimedia/QMediaPlayer>
#include <QtMultimedia/QAudioOutput>
#include <QtMultimedia/QMediaMetaData>

class MetadataReader : public QObject
{
    Q_OBJECT

public:
    explicit MetadataReader(QObject *parent = nullptr);
    ~MetadataReader();

    Q_INVOKABLE void readMetadata(const QUrl &url);

signals:
    void metadataReady(const QString &title, const QString &artist, 
                       const QString &album, qint64 duration);

private slots:
    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);

private:
    QMediaPlayer *m_player;
    QAudioOutput *m_audioOutput;
};

#endif // METADATAREADER_H