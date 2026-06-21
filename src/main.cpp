#include <QApplication>

#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QApplication::setApplicationName("MoyaZapisnayaKnizhka");
    QApplication::setOrganizationName("UniProject");
    QApplication::setApplicationDisplayName("Моя записная книжка");

    MainWindow window;
    window.show();

    return QApplication::exec();
}
