#pragma once
#include "IPlatformModule.h"

// Placeholder: ainda não implementa leitura especializada nem identificação Xbox One.
class XboxOneModule final : public IPlatformModule
{
public:
    QString platformName() const override;
    bool canIdentify(const QString &rootPath) const override;
    QString identify(const QString &rootPath) const override;
};
