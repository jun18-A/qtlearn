#include <QDebug>
#include <QObject>

class MetadataReader : public QObject
{
    Q_OBJECT
public:
    explicit MetadataReader(QObject *parent = nullptr) : QObject(parent)
    {
        qDebug() << "MetadataReader initialized (placeholder)";
    }
};

#include "metadatareader.cpp"
#include "metadatareader.moc"
