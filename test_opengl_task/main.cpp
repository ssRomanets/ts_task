#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    MainWindow mainWindow;
    mainWindow.resize(1900, 950);
    mainWindow.setMinimumSize(QSize(1900, 950));
    mainWindow.setMaximumSize(QSize(1900, 950));
    mainWindow.show();

    return a.exec();
}
