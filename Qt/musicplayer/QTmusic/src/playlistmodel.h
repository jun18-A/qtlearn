#ifndef PLAYLISTMODEL_H
#define PLAYLISTMODEL_H

#include <QAbstractListModel>
#include <QUrl>
#include <QVector>

struct SongInfo {
    QString title;
    QString artist;
    QString album;
    qint64 duration;
    QUrl url;
};

class PlaylistModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)
    Q_PROPERTY(int currentIndex READ currentIndex WRITE setCurrentIndex NOTIFY currentIndexChanged)

public:
    enum Roles {
        TitleRole = Qt::UserRole + 1,
        ArtistRole,
        AlbumRole,
        DurationRole,
        UrlRole
    };

    explicit PlaylistModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    int count() const;
    int currentIndex() const;
    void setCurrentIndex(int index);

    Q_INVOKABLE void addSong(const QUrl &url, const QString &title, 
                             const QString &artist, const QString &album, 
                             qint64 duration);
    Q_INVOKABLE void removeSong(int index);
    Q_INVOKABLE void clear();
    Q_INVOKABLE QUrl getUrl(int index) const;

signals:
    void countChanged();
    void currentIndexChanged();

private:
    QVector<SongInfo> m_songs;
    int m_currentIndex;
};

#endif // PLAYLISTMODEL_H
