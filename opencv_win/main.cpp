
#include <QApplication>

#include "mainwindow.h"
#include "cameratest.h"
#include "livetest.h"
#include "xrtmpstreamer.h"
#include "playtest.h"
#include "Xplay/XDemuxThread.h"


#include "Xplay/XPlay2.h"


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
//    MainWindow w;
//    w.show();
//    CameraTest::main();
//    LiveTest::main();
//    XRtmpStreamer w;
//    w.show();



//    tt.Init();
//    tt.start();

    XPlay2 w;
    w.show();

    //初始化gl窗口
//    TestThread tt;
//    w.ui.video->Init(tt.demux.width, tt.demux.height);
//    tt.video = w.ui.video;
//    tt.Init();
//    tt.start();
    XDemuxThread dt;
    const char *url = RTMP_SERVER_URL;
    //url = "killer.mp4";
    dt.Open(url, w.ui.video);
    dt.Start();

    return a.exec();

}
