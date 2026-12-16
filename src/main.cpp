// MAIN file
// FILE: src/main.cpp
// AUTHOR: Rastislav Zelonka
// PURPOUSE: SYSTEM MONITORING APPLICATION
// Detail: application that shows information about device performance, hardware utilization network statuses basic user info and other
// CHANGE LOG:
//version V01.0.1 | 16.12.2025 - Rastislav Zelonka - creating Main function and displaying app window created by MainWindow class

#include <QApplication>
#include "MainWindow.h"


int main(int argc, char *argv[])
{
    QApplication app(argc,argv);
    
    MainWindow window;
    window.show();

    return app.exec();
}
