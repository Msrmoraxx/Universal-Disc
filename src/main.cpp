#include "MainWindow.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QCoreApplication::setApplicationName("Universal Disc");
    QCoreApplication::setOrganizationName("UniversalDiscProject");
    QCoreApplication::setApplicationVersion("0.3.0");

    MainWindow window;
    window.show();
    return app.exec();
}
