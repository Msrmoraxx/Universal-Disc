#include "PS4Module.h"

QString PS4Module::platformName() const { return QStringLiteral("PlayStation 4"); }
bool PS4Module::canIdentify(const QString &) const { return false; }
QString PS4Module::identify(const QString &) const
{
    return QStringLiteral("Módulo planeado. Identificação PS4 ainda não implementada.");
}
