#include "playlistmodel.h"
#include <QDebug>

PlaylistModel::PlaylistModel(QObject *parent)
    : QAbstractListModel(parent)
    , m_currentIndex(-1)
{
    qDebug() << "PlaylistModel initialized";
}

int PlaylistModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_songs.count();
}

QVariant PlaylistModel::data(const QModelIndex &index, int role) const
{
    if (index.row() < 0 || index.row() >= m_songs.count())
        return QVariant();

    const SongInfo &song = m_songs[index.row()];
    switch (role) {
    case TitleRole:
        return song.title;
    case ArtistRole:
        return song.artist;
    case AlbumRole:
        return song.album;
    case DurationRole:
        return song.duration;
    case UrlRole:
        return song.url;
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> PlaylistModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[TitleRole] = "title";
    roles[ArtistRole] = "artist";
    roles[AlbumRole] = "album";
    roles[DurationRole] = "duration";
    roles[UrlRole] = "url";
    return roles;
}

int PlaylistModel::count() const
{
    return m_songs.count();
}

int PlaylistModel::currentIndex() const
{
    return m_currentIndex;
}

void PlaylistModel::setCurrentIndex(int index)
{
    if (m_currentIndex != index) {
        m_currentIndex = index;
        emit currentIndexChanged();
    }
}

void PlaylistModel::addSong(const QUrl &url, const QString &title, 
                            const QString &artist, const QString &album, 
                            qint64 duration)
{
    SongInfo song;
    song.url = url;
    song.title = title;
    song.artist = artist;
    song.album = album;
    song.duration = duration;
    
    beginInsertRows(QModelIndex(), m_songs.count(), m_songs.count());
    m_songs.append(song);
    endInsertRows();
    
    emit countChanged();
}

void PlaylistModel::removeSong(int index)
{
    if (index < 0 || index >= m_songs.count())
        return;
    
    beginRemoveRows(QModelIndex(), index, index);
    m_songs.removeAt(index);
    endRemoveRows();
    
    if (m_currentIndex >= m_songs.count()) {
        setCurrentIndex(m_songs.count() - 1);
    }
    
    emit countChanged();
}

void PlaylistModel::clear()
{
    if (m_songs.isEmpty())
        return;
    
    beginResetModel();
    m_songs.clear();
    m_currentIndex = -1;
    endResetModel();
    
    emit countChanged();
    emit currentIndexChanged();
}

QUrl PlaylistModel::getUrl(int index) const
{
    if (index < 0 || index >= m_songs.count())
        return QUrl();
    return m_songs[index].url;
}

#include "playlistmodel.moc"
