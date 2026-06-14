// Written by Wei Gong (open-src@qq.com) 2025-06-02

#ifndef MUSICMANAGER_H
#define MUSICMANAGER_H

#include <QObject>

class MusicManager : public QObject
{
    Q_OBJECT

public:
    explicit MusicManager(QObject *parent = nullptr);
};

#endif // MUSICMANAGER_H