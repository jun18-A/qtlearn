#pragma once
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