#include "playlistmodel.h"
#include <QDebug>

PlaylistModel::PlaylistModel(QObject *parent)
    : QObject(parent)
{
    qDebug() << "PlaylistModel initialized (placeholder)";
}

#include "moc_playlistmodel.cpp"
