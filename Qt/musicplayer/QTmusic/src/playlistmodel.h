// Written by Wei Gong (open-src@qq.com) 2025-06-02

#ifndef PLAYLISTMODEL_H
#define PLAYLISTMODEL_H

#include <QObject>

class PlaylistModel : public QObject
{
    Q_OBJECT

public:
    explicit PlaylistModel(QObject *parent = nullptr);
};

#endif // PLAYLISTMODEL_H