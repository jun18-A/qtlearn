#pragma once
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