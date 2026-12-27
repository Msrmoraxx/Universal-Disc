#pragma once

#include "IPlatformModule.h"

struct PCIdentification
{
    bool recognized = false;
    QString title;
    QString executablePath;
    QString installerPath;
    QString description;
};

class PCModule final : public IPlatformModule
{
public:
    QString platformName() const override;
    bool canIdentify(const QString &rootPath) const override;
    QString identify(const QString &rootPath) const override;

    PCIdentification analyze(const QString &rootPath) const;
};
