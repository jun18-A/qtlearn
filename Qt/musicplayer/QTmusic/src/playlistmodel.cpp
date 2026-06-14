#include <QDebug>
#include <QObject>
#include "playlistmodel.moc"
class PlaylistModel : public QObject
{
    Q_OBJECT
public:
    explicit PlaylistModel(QObject *parent = nullptr) : QObject(parent)
    {
        qDebug() << "PlaylistModel initialized (placeholder)";
    }
};
