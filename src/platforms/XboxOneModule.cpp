#include "XboxOneModule.h"

QString XboxOneModule::platformName() const { return QStringLiteral("Xbox One"); }
bool XboxOneModule::canIdentify(const QString &) const { return false; }
QString XboxOneModule::identify(const QString &) const
{
    return QStringLiteral("Módulo planeado. Identificação Xbox One ainda não implementada.");
}
