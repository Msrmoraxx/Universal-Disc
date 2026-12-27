#pragma once

#include <QJsonArray>
#include <QJsonObject>
#include <QString>
#include <QVector>

struct GameEntry {
    QString title;
    QString platform;
    QString status;
    QString description;
    QString sourcePath;
    QString executablePath;
    QString sourceId;
};

class GameLibrary
{
public:
    GameLibrary();

    QVector<GameEntry> games() const;
    bool addGame(const GameEntry &game);
    QString storagePath() const;

private:
    void load();
    void save() const;

    QVector<GameEntry> m_games;
    QString m_path;
};
