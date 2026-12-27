#include "MainWindow.h"


#include <QDateTime>
#include <QFileDialog>
#include <QFont>
#include <QFrame>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QListWidget>
#include <QLineEdit>
#include <QMessageBox>
#include <QPainter>
#include <QPushButton>
#include <QScrollBar>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

namespace {
const QString kStyle = R"(
QMainWindow, QWidget { background: #0b1020; color: #e8eefc; font-family: "Segoe UI"; font-size: 10pt; }
QLabel#Title { font-size: 25pt; font-weight: 800; color: #f4f7ff; }
QLabel#Accent { color: #63d7ff; font-weight: 700; letter-spacing: 2px; }
QLabel#Muted { color: #9ba9c7; }
QFrame#Panel { background: #121a2d; border: 1px solid #24314d; border-radius: 14px; }
QPushButton { background: #1c2a46; color: #f4f7ff; border: 1px solid #34476d; border-radius: 8px; padding: 10px 14px; font-weight: 700; }
QPushButton:hover { background: #263c63; border-color: #63d7ff; }
QPushButton#Primary { background: #087ea4; border: 1px solid #22b8e6; }
QPushButton#Primary:hover { background: #0b96bf; }
QListWidget { background: transparent; border: none; outline: none; }
QListWidget::item { background: #17223a; border: 1px solid #273755; border-radius: 10px; margin: 5px; padding: 8px; }
QListWidget::item:selected { background: #20395b; border: 1px solid #63d7ff; }
QScrollBar:vertical { background: #11192b; width: 10px; margin: 2px; }
QScrollBar::handle:vertical { background: #34476d; border-radius: 4px; min-height: 25px; }
)";
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("Universal Disc"));
    resize(1180, 760);
    setMinimumSize(900, 620);
    setStyleSheet(kStyle);
    buildUi();
    refreshDrives();
    populateLibrary();

    m_scanTimer = new QTimer(this);
    m_scanTimer->setInterval(3000);
    connect(m_scanTimer, &QTimer::timeout, this, &MainWindow::refreshDrives);
    m_scanTimer->start();
}

QFrame *MainWindow::makePanel()
{
    auto *panel = new QFrame;
    panel->setObjectName("Panel");
    return panel;
}

void MainWindow::buildUi()
{
    auto *central = new QWidget;
    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(24, 22, 24, 20);
    root->setSpacing(16);

    auto *top = new QHBoxLayout;
    auto *branding = new QVBoxLayout;
    auto *eyebrow = new QLabel("DISCOVERY • LIBRARY • COMPATIBILITY");
    eyebrow->setObjectName("Accent");
    auto *title = new QLabel("UNIVERSAL DISC");
    title->setObjectName("Title");
    auto *subtitle = new QLabel("O teu centro de descoberta de jogos físicos.");
    subtitle->setObjectName("Muted");
    branding->addWidget(eyebrow);
    branding->addWidget(title);
    branding->addWidget(subtitle);
    top->addLayout(branding);
    top->addStretch();

    auto *statusPill = new QLabel("  V0.3  •  WINDOWS 11  ");
    statusPill->setStyleSheet("background:#172a43;color:#63d7ff;border:1px solid #315477;border-radius:10px;padding:10px;font-weight:700;");
    top->addWidget(statusPill, 0, Qt::AlignTop);
    root->addLayout(top);

    auto *content = new QHBoxLayout;
    content->setSpacing(16);

    auto *leftPanel = makePanel();
    leftPanel->setMinimumWidth(300);
    leftPanel->setMaximumWidth(380);
    auto *left = new QVBoxLayout(leftPanel);
    left->setContentsMargins(18, 18, 18, 18);
    auto *driveHeading = new QLabel("LEITORES ÓPTICOS");
    driveHeading->setObjectName("Accent");
    left->addWidget(driveHeading);
    auto *driveInfo = new QLabel("Unidades reconhecidas pelo Windows");
    driveInfo->setObjectName("Muted");
    left->addWidget(driveInfo);

    m_driveList = new QListWidget;
    m_driveList->setMinimumHeight(160);
    left->addWidget(m_driveList, 1);
    connect(m_driveList, &QListWidget::currentRowChanged, this, [this](int) { showSelectedDrive(); });

    m_refreshButton = new QPushButton("↻  Atualizar deteção");
    m_refreshButton->setObjectName("Primary");
    connect(m_refreshButton, &QPushButton::clicked, this, &MainWindow::refreshDrives);
    left->addWidget(m_refreshButton);

    auto *detailTitle = new QLabel("DETALHES DA UNIDADE");
    detailTitle->setObjectName("Accent");
    left->addSpacing(8);
    left->addWidget(detailTitle);
    m_driveDetails = new QLabel("A procurar unidades…");
    m_driveDetails->setObjectName("Muted");
    m_driveDetails->setWordWrap(true);
    m_driveDetails->setMinimumHeight(95);
    left->addWidget(m_driveDetails);

    auto *rightPanel = makePanel();
    auto *right = new QVBoxLayout(rightPanel);
    right->setContentsMargins(18, 18, 18, 18);
    auto *libraryTop = new QHBoxLayout;
    auto *libraryTitle = new QLabel("A TUA BIBLIOTECA");
    libraryTitle->setObjectName("Accent");
    libraryTop->addWidget(libraryTitle);
    libraryTop->addStretch();
    auto *addButton = new QPushButton("+  Adicionar jogo");
    connect(addButton, &QPushButton::clicked, this, &MainWindow::addLibraryEntry);
    libraryTop->addWidget(addButton);
    right->addLayout(libraryTop);

    auto *libraryHint = new QLabel("Capas de substituição incluídas; os exemplos podem ser editados ou removidos no JSON.");
    libraryHint->setObjectName("Muted");
    libraryHint->setWordWrap(true);
    right->addWidget(libraryHint);

    m_gameList = new QListWidget;
    m_gameList->setViewMode(QListView::IconMode);
    m_gameList->setResizeMode(QListView::Adjust);
    m_gameList->setMovement(QListView::Static);
    m_gameList->setWrapping(true);
    m_gameList->setWordWrap(true);
    m_gameList->setSpacing(8);
    m_gameList->setGridSize(QSize(155, 225));
    m_gameList->setIconSize(QSize(120, 150));
    right->addWidget(m_gameList, 1);

    content->addWidget(leftPanel);
    content->addWidget(rightPanel, 1);
    root->addLayout(content, 1);

    auto *footer = new QHBoxLayout;
    m_statusLabel = new QLabel("Pronto.");
    m_statusLabel->setObjectName("Muted");
    footer->addWidget(m_statusLabel);
    footer->addStretch();
    auto *disclaimer = new QLabel("Leitura ≠ identificação ≠ execução");
    disclaimer->setStyleSheet("color:#f0bd72;font-weight:700;");
    footer->addWidget(disclaimer);
    root->addLayout(footer);

    setCentralWidget(central);
}

void MainWindow::refreshDrives()
{
    if (m_refreshButton)
        m_refreshButton->setEnabled(false);

    const QVector<OpticalDrive> scannedDrives = DiscScanner::scan();
    QHash<QString, QString> currentStates;
    bool addedGame = false;

    for (const OpticalDrive &drive : scannedDrives) {
        const QString state = QStringLiteral("%1|%2|%3|%4")
            .arg(drive.ready ? QStringLiteral("ready") : QStringLiteral("not-ready"))
            .arg(drive.volumeLabel)
            .arg(drive.fileSystem)
            .arg(drive.volumeSerialNumber);
        currentStates.insert(drive.rootPath, state);

        const bool stateChanged = !m_driveStates.contains(drive.rootPath)
            || m_driveStates.value(drive.rootPath) != state;
        if (stateChanged && drive.ready) {
            const int beforeCount = m_library.games().size();
            processDrive(drive);
            if (m_library.games().size() > beforeCount)
                addedGame = true;
        }
    }

    const bool drivesChanged = currentStates != m_driveStates;
    m_driveStates = currentStates;
    m_drives = scannedDrives;

    if (drivesChanged || m_driveList->count() == 0) {
        m_driveList->clear();

        for (const OpticalDrive &drive : m_drives) {
            auto *item = new QListWidgetItem(QStringLiteral("◉  %1\n    %2")
                .arg(drive.displayName,
                     drive.ready ? QStringLiteral("Disco acessível") : QStringLiteral("Sem disco legível / formato não reconhecido")));
            item->setData(Qt::UserRole, drive.rootPath);
            m_driveList->addItem(item);
        }

        if (m_drives.isEmpty()) {
            auto *item = new QListWidgetItem("Nenhuma unidade óptica detetada.\nLiga um leitor CD/DVD/Blu-ray e atualiza.");
            item->setFlags(Qt::NoItemFlags);
            m_driveList->addItem(item);
            m_driveDetails->setText("O Universal Disc continua a funcionar sem leitor ligado.\n\nNota: alguns leitores virtuais também podem ser apresentados pelo Windows.");
        } else {
            m_driveList->setCurrentRow(0);
        }
    }

    if (addedGame) {
        populateLibrary();
        m_statusLabel->setText(QStringLiteral("Foi identificado um possível jogo ou software de PC e adicionado à biblioteca."));
    } else if (m_drives.isEmpty()) {
        m_statusLabel->setText(QStringLiteral("Não foram encontradas unidades ópticas."));
    } else {
        m_statusLabel->setText(QStringLiteral("%1 unidade(s) óptica(s) encontrada(s). Monitorização automática ativa.")
                                   .arg(m_drives.size()));
    }

    if (m_refreshButton)
        m_refreshButton->setEnabled(true);
}

void MainWindow::processDrive(const OpticalDrive &drive)
{
    const PCIdentification result = m_pcModule.analyze(drive.rootPath);
    if (!result.recognized || result.title.trimmed().isEmpty())
        return;

    QString description = result.description;
    if (!result.executablePath.isEmpty())
        description += QStringLiteral("\nExecutável: %1").arg(result.executablePath);
    if (!result.installerPath.isEmpty())
        description += QStringLiteral("\nInstalador: %1").arg(result.installerPath);
    description += QStringLiteral("\nOrigem: %1").arg(drive.rootPath);

    m_library.addGame({
        result.title,
        QStringLiteral("PC"),
        QStringLiteral("Identificação provável"),
        description,
        drive.rootPath,
        result.executablePath,
        QStringLiteral("%1|%2|%3")
            .arg(drive.rootPath)
            .arg(drive.volumeSerialNumber)
            .arg(drive.volumeLabel)
    });
}

void MainWindow::showSelectedDrive()
{
    const int row = m_driveList->currentRow();
    if (row < 0 || row >= m_drives.size())
        return;

    const OpticalDrive &drive = m_drives.at(row);
    QString text = QStringLiteral("Caminho: %1\nEstado: %2")
        .arg(drive.rootPath, drive.ready ? QStringLiteral("Volume acessível") : QStringLiteral("Sem volume legível"));
    text += QStringLiteral("\nEtiqueta: %1").arg(drive.volumeLabel.isEmpty() ? QStringLiteral("—") : drive.volumeLabel);
    text += QStringLiteral("\nSistema de ficheiros: %1").arg(drive.fileSystem.isEmpty() ? QStringLiteral("Não disponível") : drive.fileSystem);
    text += QStringLiteral("\n\nIsto não confirma compatibilidade com discos de consola.");
    m_driveDetails->setText(text);
}

QPixmap MainWindow::makeCover(const QString &title, const QString &platform, int seed) const
{
    QPixmap pix(240, 300);
    pix.fill(QColor("#111a2d"));
    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);
    const QColor accent = (seed % 2 == 0) ? QColor("#087ea4") : QColor("#7653d6");
    p.fillRect(QRect(0, 0, 240, 300), QColor("#10182b"));
    p.fillRect(QRect(0, 0, 240, 11), accent);
    p.setPen(Qt::NoPen);
    p.setBrush(accent.darker(145));
    p.drawEllipse(QRect(45 + (seed % 3) * 12, 45, 150, 150));
    p.setBrush(accent);
    p.drawEllipse(QRect(70, 70, 100, 100));
    p.setPen(QPen(QColor("#eaf4ff"), 4));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(QRect(93, 93, 54, 54));
    p.setPen(QColor("#f2f6ff"));
    QFont font = p.font();
    font.setBold(true);
    font.setPixelSize(19);
    p.setFont(font);
    p.drawText(QRect(14, 210, 212, 48), Qt::AlignCenter | Qt::TextWordWrap, title.left(26));
    p.setPen(QColor("#70dfff"));
    font.setPixelSize(12);
    p.setFont(font);
    p.drawText(QRect(10, 266, 220, 20), Qt::AlignCenter, platform.toUpper());
    p.end();
    return pix;
}

void MainWindow::populateLibrary()
{
    m_gameList->clear();
    const auto games = m_library.games();
    int seed = 0;
    for (const GameEntry &game : games) {
        auto *item = new QListWidgetItem(QIcon(makeCover(game.title, game.platform, seed++)),
                                         game.title + "\n" + game.platform + " • " + game.status);
        item->setTextAlignment(Qt::AlignHCenter);
        item->setToolTip(game.description);
        item->setSizeHint(QSize(145, 215));
        m_gameList->addItem(item);
    }
}

void MainWindow::addLibraryEntry()
{
    bool ok = false;
    const QString title = QInputDialog::getText(this, "Adicionar jogo", "Nome do jogo:", QLineEdit::Normal, {}, &ok);
    if (!ok || title.trimmed().isEmpty())
        return;

    const QStringList platforms = {"PC", "PlayStation 4", "Xbox One", "PlayStation 5", "Xbox Series X/S", "Por identificar"};
    const QString platform = QInputDialog::getItem(this, "Plataforma", "Escolhe a plataforma:", platforms, 0, false, &ok);
    if (!ok)
        return;

    const bool added = m_library.addGame({title.trimmed(), platform, "Adicionado manualmente",
                       "Entrada criada pelo utilizador. A plataforma não foi verificada automaticamente."});
    if (added) {
        populateLibrary();
        m_statusLabel->setText(QStringLiteral("Jogo adicionado: %1").arg(title.trimmed()));
    } else {
        m_statusLabel->setText(QStringLiteral("Esse jogo já existe na biblioteca."));
    }
}
