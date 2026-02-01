#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    MainWindow window;
    window.setWindowTitle("PID Controller Tuning - Real-time");
    window.resize(1200, 800);
    window.show();
    
    return app.exec();
}

