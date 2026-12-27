#pragma once

#include <QString>
#include <QtGlobal>
#include <QVector>

struct OpticalDrive
{
    QString rootPath;       // Caminho da raiz da unidade
    QString displayName;    // Nome apresentado na interface
    QString volumeLabel;    // Etiqueta do disco, se estiver disponível
    QString fileSystem;     // Sistema de ficheiros, se estiver disponível
    quint32 volumeSerialNumber = 0; // Identificador do volume, quando disponível
    bool ready = false;
};

class DiscScanner
{
public:
    static QVector<OpticalDrive> scan();
};
