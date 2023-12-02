
#include <QApplication>

//#include "mainwindow.h"
#include "cameratest.h"
#include "livetest.h"



int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
//    MainWindow w;
//    w.show();
//    CameraTest::main();
    livetest::main();
    return a.exec();

}
