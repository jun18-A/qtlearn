// Written by Wei Gong (open-src@qq.com) 2025-06-02

#ifndef METADATAREADER_H
#define METADATAREADER_H

#include <QObject>

class MetadataReader : public QObject
{
    Q_OBJECT

public:
    explicit MetadataReader(QObject *parent = nullptr);
};

#endif // METADATAREADER_H