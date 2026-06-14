#include <QDebug>
#include <QObject>
#include "musicmanager.moc"

class MusicManager : public QObject
{
    Q_OBJECT
public:
    explicit MusicManager(QObject *parent = nullptr) : QObject(parent)
    {
        qDebug() << "MusicManager initialized (placeholder)";
    }
};
