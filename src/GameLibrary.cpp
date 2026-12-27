#include "GameLibrary.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>

namespace {
QString normalizedPath(const QString &path)
{
    if (path.trimmed().isEmpty())
        return {};

    return QDir::cleanPath(QFileInfo(path).absoluteFilePath());
}

bool sameGame(const GameEntry &a, const GameEntry &b)
{
    if (!a.sourceId.isEmpty() && !b.sourceId.isEmpty()) {
        return QString::compare(a.sourceId, b.sourceId, Qt::CaseInsensitive) == 0;
    }

    if (!a.sourcePath.isEmpty() && !b.sourcePath.isEmpty()) {
        return QString::compare(normalizedPath(a.sourcePath),
                                normalizedPath(b.sourcePath),
                                Qt::CaseInsensitive) == 0;
    }

    return QString::compare(a.title.trimmed(), b.title.trimmed(), Qt::CaseInsensitive) == 0
        && QString::compare(a.platform.trimmed(), b.platform.trimmed(), Qt::CaseInsensitive) == 0;
}
}

GameLibrary::GameLibrary()
{
    const QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(base);
    m_path = base + QStringLiteral("/library.json");
    load();

    if (m_games.isEmpty()) {
        m_games = {
            {QStringLiteral("Biblioteca pronta"), QStringLiteral("PC"), QStringLiteral("Exemplo"),
             QStringLiteral("Adiciona os teus jogos à biblioteca."), {}, {}, {}},
            {QStringLiteral("Disco por identificar"), QStringLiteral("Por identificar"), QStringLiteral("A aguardar"),
             QStringLiteral("Insere um disco e atualiza a deteção de unidades."), {}, {}, {}}
        };
        save();
    }
}

QVector<GameEntry> GameLibrary::games() const
{
    return m_games;
}

bool GameLibrary::addGame(const GameEntry &game)
{
    if (game.title.trimmed().isEmpty())
        return false;

    for (const GameEntry &existing : m_games) {
        if (sameGame(existing, game))
            return false;
    }

    m_games.push_back(game);
    save();
    return true;
}

QString GameLibrary::storagePath() const
{
    return m_path;
}

void GameLibrary::load()
{
    QFile file(m_path);
    if (!file.open(QIODevice::ReadOnly))
        return;

    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isArray())
        return;

    for (const QJsonValue &value : doc.array()) {
        if (!value.isObject())
            continue;

        const QJsonObject obj = value.toObject();
        m_games.push_back({
            obj.value("title").toString(),
            obj.value("platform").toString(),
            obj.value("status").toString(),
            obj.value("description").toString(),
            obj.value("sourcePath").toString(),
            obj.value("executablePath").toString(),
            obj.value("sourceId").toString()
        });
    }
}

void GameLibrary::save() const
{
    QJsonArray array;
    for (const GameEntry &game : m_games) {
        QJsonObject obj;
        obj.insert("title", game.title);
        obj.insert("platform", game.platform);
        obj.insert("status", game.status);
        obj.insert("description", game.description);
        obj.insert("sourcePath", game.sourcePath);
        obj.insert("executablePath", game.executablePath);
        obj.insert("sourceId", game.sourceId);
        array.append(obj);
    }

    QFile file(m_path);
    if (file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        file.write(QJsonDocument(array).toJson(QJsonDocument::Indented));
}
