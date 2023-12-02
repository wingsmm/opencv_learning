
#include <QApplication>

//#include "mainwindow.h"
#include "cameratest.h"



int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
//    MainWindow w;
//    w.show();
    CameraTest::main();

    return a.exec();

}
