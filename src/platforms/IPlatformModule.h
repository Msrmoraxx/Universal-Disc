#pragma once

#include <QString>
#include <QStringList>

// Interface comum para futuros identificadores de plataformas.
// Os módulos iniciais são placeholders e não quebram encriptação nem autenticação.
class IPlatformModule
{
public:
    virtual ~IPlatformModule() = default;
    virtual QString platformName() const = 0;
    virtual bool canIdentify(const QString &rootPath) const = 0;
    virtual QString identify(const QString &rootPath) const = 0;
};
