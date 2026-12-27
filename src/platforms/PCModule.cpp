#include "PCModule.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSet>
#include <QStringList>

namespace {
QString cleanAutorunValue(QString value)
{
    value = value.trimmed();
    if (value.size() >= 2 && value.startsWith('"') && value.endsWith('"'))
        value = value.mid(1, value.size() - 2);
    return QDir::fromNativeSeparators(value.trimmed());
}

QString readAutorunValue(const QString &filePath, const QString &wantedKey)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return {};

    const QString content = QString::fromLocal8Bit(file.readAll());
    bool inAutorunSection = false;

    for (QString line : content.split(QChar('\n'))) {
        line = line.trimmed();
        if (line.isEmpty() || line.startsWith(';') || line.startsWith('#'))
            continue;

        if (line.startsWith('[') && line.endsWith(']')) {
            inAutorunSection = line.mid(1, line.size() - 2).trimmed().compare(
                QStringLiteral("autorun"), Qt::CaseInsensitive) == 0;
            continue;
        }

        if (!inAutorunSection)
            continue;

        const qsizetype equals = line.indexOf('=');
        if (equals < 0)
            continue;

        const QString key = line.left(equals).trimmed();
        if (key.compare(wantedKey, Qt::CaseInsensitive) == 0)
            return cleanAutorunValue(line.mid(equals + 1));
    }

    return {};
}

bool isGenericExecutableName(const QString &baseName)
{
    static const QSet<QString> genericNames = {
        QStringLiteral("setup"), QStringLiteral("install"), QStringLiteral("installer"),
        QStringLiteral("uninstall"), QStringLiteral("unins"), QStringLiteral("autorun"),
        QStringLiteral("launcher"), QStringLiteral("update"), QStringLiteral("patch")
    };

    const QString lower = baseName.toLower();
    if (genericNames.contains(lower))
        return true;
    return lower.startsWith(QStringLiteral("unins")) || lower.startsWith(QStringLiteral("setup_"));
}

QString titleFromFile(const QString &path)
{
    QString title = QFileInfo(path).completeBaseName().trimmed();
    title.replace('_', ' ');
    title.replace('-', ' ');
    return title;
}
}

QString PCModule::platformName() const
{
    return QStringLiteral("PC");
}

bool PCModule::canIdentify(const QString &rootPath) const
{
    return analyze(rootPath).recognized;
}

QString PCModule::identify(const QString &rootPath) const
{
    const PCIdentification result = analyze(rootPath);
    if (!result.recognized)
        return QStringLiteral("Não foram encontrados indícios suficientes de um jogo ou instalador de PC.");

    QString text = QStringLiteral("Possível conteúdo de PC: %1").arg(result.title);
    if (!result.executablePath.isEmpty())
        text += QStringLiteral("\nExecutável: %1").arg(QFileInfo(result.executablePath).fileName());
    if (!result.installerPath.isEmpty())
        text += QStringLiteral("\nInstalador: %1").arg(QFileInfo(result.installerPath).fileName());
    text += QStringLiteral("\n\n%1").arg(result.description);
    return text;
}

PCIdentification PCModule::analyze(const QString &rootPath) const
{
    PCIdentification result;
    const QDir root(rootPath);
    if (!root.exists()) {
        result.description = QStringLiteral("A unidade não está acessível.");
        return result;
    }

    const QString autorunPath = root.filePath(QStringLiteral("autorun.inf"));
    QString autorunTarget;
    QString autorunLabel;
    if (QFileInfo::exists(autorunPath)) {
        autorunTarget = readAutorunValue(autorunPath, QStringLiteral("open"));
        if (autorunTarget.isEmpty())
            autorunTarget = readAutorunValue(autorunPath, QStringLiteral("shellexecute"));
        autorunLabel = readAutorunValue(autorunPath, QStringLiteral("label"));
    }

    QStringList executableCandidates;
    QStringList installerCandidates;
    const QFileInfoList rootFiles = root.entryInfoList(QDir::Files | QDir::NoDotAndDotDot, QDir::Name);
    for (const QFileInfo &info : rootFiles) {
        const QString suffix = info.suffix().toLower();
        if (suffix == QStringLiteral("exe"))
            executableCandidates.push_back(info.absoluteFilePath());
        else if (suffix == QStringLiteral("msi"))
            installerCandidates.push_back(info.absoluteFilePath());
    }

    // Pesquisa limitada às pastas de primeiro nível para evitar uma varredura
    // profunda e lenta de discos com muitos ficheiros.
    const QFileInfoList directories = root.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
    for (const QFileInfo &directory : directories) {
        const QDir child(directory.absoluteFilePath());
        const QFileInfoList childFiles = child.entryInfoList(QDir::Files | QDir::NoDotAndDotDot, QDir::Name);
        for (const QFileInfo &info : childFiles) {
            const QString suffix = info.suffix().toLower();
            if (suffix == QStringLiteral("exe"))
                executableCandidates.push_back(info.absoluteFilePath());
            else if (suffix == QStringLiteral("msi"))
                installerCandidates.push_back(info.absoluteFilePath());
        }
    }

    const QString normalizedAutorunTarget = QDir::cleanPath(root.filePath(autorunTarget));
    if (!autorunTarget.isEmpty() && QFileInfo::exists(normalizedAutorunTarget)
        && normalizedAutorunTarget.endsWith(QStringLiteral(".exe"), Qt::CaseInsensitive)) {
        result.executablePath = QFileInfo(normalizedAutorunTarget).absoluteFilePath();
    }

    if (result.executablePath.isEmpty()) {
        for (const QString &candidate : executableCandidates) {
            if (!isGenericExecutableName(QFileInfo(candidate).completeBaseName())) {
                result.executablePath = candidate;
                break;
            }
        }
    }

    if (!installerCandidates.isEmpty())
        result.installerPath = installerCandidates.first();

    if (!result.executablePath.isEmpty()) {
        result.title = !autorunLabel.isEmpty()
            ? autorunLabel
            : titleFromFile(result.executablePath);
        result.recognized = true;
        result.description = QStringLiteral(
            "Identificação heurística baseada num executável encontrado no disco. "
            "O ficheiro pode pertencer a um instalador, ferramenta ou aplicação e não confirma, por si só, que seja um jogo.");
    } else if (!result.installerPath.isEmpty() && !QFileInfo::exists(autorunPath)) {
        result.title = titleFromFile(result.installerPath);
        result.recognized = true;
        result.description = QStringLiteral(
            "Foi encontrado um pacote MSI. É uma possível aplicação ou jogo para PC; "
            "o conteúdo ainda não foi confirmado.");
    } else if (!result.installerPath.isEmpty() && QFileInfo::exists(autorunPath)) {
        result.title = !autorunLabel.isEmpty()
            ? autorunLabel
            : titleFromFile(result.installerPath);
        result.recognized = true;
        result.description = QStringLiteral(
            "Foram encontrados autorun.inf e um pacote MSI. Isto é um indício de software para PC, "
            "mas não confirma que seja um jogo.");
    } else if (QFileInfo::exists(autorunPath)) {
        result.title = !autorunLabel.isEmpty() ? autorunLabel : QStringLiteral("Conteúdo com autorun");
        result.recognized = !autorunTarget.isEmpty();
        result.description = QStringLiteral("Foi encontrado autorun.inf, mas não foi possível confirmar o alvo indicado.");
    }

    return result;
}
