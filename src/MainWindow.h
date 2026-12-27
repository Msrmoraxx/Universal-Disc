#pragma once

#include "DiscScanner.h"
#include "GameLibrary.h"
#include "platforms/PCModule.h"

#include <QHash>
#include <QMainWindow>

class QLabel;
class QListWidget;
class QListWidgetItem;
class QPushButton;
class QFrame;
class QPixmap;
class QTimer;

class MainWindow final : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void refreshDrives();
    void showSelectedDrive();
    void addLibraryEntry();

private:
    void buildUi();
    void populateLibrary();
    void processDrive(const OpticalDrive &drive);
    QPixmap makeCover(const QString &title, const QString &platform, int seed) const;
    QFrame *makePanel();

    GameLibrary m_library;
    PCModule m_pcModule;
    QVector<OpticalDrive> m_drives;
    QHash<QString, QString> m_driveStates;
    QTimer *m_scanTimer = nullptr;
    QListWidget *m_driveList = nullptr;
    QListWidget *m_gameList = nullptr;
    QLabel *m_statusLabel = nullptr;
    QLabel *m_driveDetails = nullptr;
    QPushButton *m_refreshButton = nullptr;
};
