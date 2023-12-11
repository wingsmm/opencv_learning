#ifndef PLAYTEST_H
#define PLAYTEST_H


#define RTMP_SERVER_URL "rtmp://127.0.0.1:1935/live/test123"

#include <QtWidgets/QApplication>
#include <QThread>
#include <iostream>
#include "Xplay/XDemux.h"
#include "Xplay/XDecode.h"
#include "Xplay/XResample.h"
#include "Xplay/XAudioPlay.h"
#include "Xplay/XVideoWidget.h"
#include "Xplay/XAudioThread.h"
#include "Xplay/XVideoThread.h"

using namespace std;

class TestThread :public QThread
{
public:
    XAudioThread at;
    XVideoThread vt;
    void Init();

    unsigned char *pcm = new unsigned char[1024 * 1024];
    void run();

    ///测试XDemux
    XDemux demux;
    ///解码测试
    XDecode vdecode;
    //XDecode adecode;
    //XResample resample;
    XVideoWidget *video = 0;

};



class PlayTest
{
public:
    PlayTest();

    static int main();
};

#endif // PLAYTEST_H
