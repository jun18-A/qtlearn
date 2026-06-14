#include <QDebug>
#include <QObject>
#include "metadatareader.moc"
class MetadataReader : public QObject
{
    Q_OBJECT
public:
    explicit MetadataReader(QObject *parent = nullptr) : QObject(parent)
    {
        qDebug() << "MetadataReader initialized (placeholder)";
    }
};
