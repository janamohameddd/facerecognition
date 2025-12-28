#include "mainwindow.h"
#include <QApplication>
#include <QtWidgets/qmainwindow.h>
#include <iostream>

int main(int argc, char *argv[])
{
    std::cout << "Starting Face Recognition GUI..." << std::endl;

    QApplication app(argc, argv);

    std::cout << "Creating main window..." << std::endl;
    MainWindow window;

    std::cout << "Showing window..." << std::endl;
    window.show();

    std::cout << "Entering event loop..." << std::endl;
    return app.exec();
}
