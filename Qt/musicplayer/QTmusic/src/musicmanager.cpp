#include "musicmanager.h"
#include <QDebug>

MusicManager::MusicManager(QObject *parent)
    : QObject(parent)
{
    qDebug() << "MusicManager initialized (placeholder)";
}

#include "moc_musicmanager.cpp"
