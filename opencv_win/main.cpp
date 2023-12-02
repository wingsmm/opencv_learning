
#include <QApplication>

//#include "mainwindow.h"
#include "cameratest.h"
#include "livetest.h"
#include "xrtmpstreamer.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
//    MainWindow w;
//    w.show();
//    CameraTest::main();
//    LiveTest::main();
    XRtmpStreamer w;
    w.show();

    return a.exec();

}
