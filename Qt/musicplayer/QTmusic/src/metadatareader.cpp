#include "metadatareader.h"
#include <QDebug>

MetadataReader::MetadataReader(QObject *parent)
    : QObject(parent)
{
    qDebug() << "MetadataReader initialized (placeholder)";
}

#include "moc_metadatareader.cpp"
