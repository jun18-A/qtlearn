#include <QDebug>
#include <QObject>

class MusicManager : public QObject
{
    Q_OBJECT
public:
    explicit MusicManager(QObject *parent = nullptr) : QObject(parent)
    {
        qDebug() << "MusicManager initialized (placeholder)";
    }
};

#include "musicmanager.cpp"
#include "musicmanager.moc"
