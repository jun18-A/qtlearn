#include <QDebug>
#include <QObject>

class PlaylistModel : public QObject
{
    Q_OBJECT
public:
    explicit PlaylistModel(QObject *parent = nullptr) : QObject(parent)
    {
        qDebug() << "PlaylistModel initialized (placeholder)";
    }
};

#include "playlistmodel.cpp"
#include "playlistmodel.moc"
