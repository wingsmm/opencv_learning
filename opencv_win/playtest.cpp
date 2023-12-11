#include "playtest.h"


PlayTest::PlayTest()
{

}

int PlayTest::main()
{

    return 0;
}

void TestThread::Init()
{

//    const char *url = RTMP_SERVER_URL;
//    //cout << "demux.Open = " << demux.Open(url);
//    //demux.Read();
//    //demux.Clear();
//    //demux.Close();
//    //url = "v1080.mp4";
//    cout << "demux.Open = " << demux.Open(url) << endl;
//    cout << "CopyVPara = " << demux.CopyVPara() << endl;
//    cout << "CopyAPara = " << demux.CopyAPara() << endl;
//    cout << "seek=" << demux.Seek(0.95) << endl;

//    /////////////////////////////
//    //cout << "vdecode.Open() = " << vdecode.Open(demux.CopyVPara()) << endl;
//    //vdecode.Clear();
//    //vdecode.Close();
//    //cout << "adecode.Open() = " << adecode.Open(demux.CopyAPara()) << endl;
//    //cout << "resample.Open = " << resample.Open(demux.CopyAPara()) << endl;
//    //XAudioPlay::Get()->channels = demux.channels;
//    //XAudioPlay::Get()->sampleRate = demux.sampleRate;

//    //cout << "XAudioPlay::Get()->Open() = " << XAudioPlay::Get()->Open()<<endl;




    const char *url = RTMP_SERVER_URL;
//    cout << "demux.Open = " << demux.Open(url);
//    demux.Read();
//    demux.Clear();
//    demux.Close();
    url = "killer.mp4";
    cout << "demux.Open = " << demux.Open(url);
    //cout << "CopyVPara = " << demux.CopyVPara() << endl;
    //cout << "CopyAPara = " << demux.CopyAPara() << endl;
    //cout << "seek=" << demux.Seek(0.95) << endl;

    /////////////////////////////
    //cout << "vdecode.Open() = " << vdecode.Open(demux.CopyVPara()) << endl;
    //vdecode.Clear();
    //vdecode.Close();
    //cout << "adecode.Open() = " << adecode.Open(demux.CopyAPara()) << endl;
    //cout << "resample.Open = " << resample.Open(demux.CopyAPara()) << endl;
    //XAudioPlay::Get()->channels = demux.channels;
    //XAudioPlay::Get()->sampleRate = demux.sampleRate;

    //cout << "XAudioPlay::Get()->Open() = " << XAudioPlay::Get()->Open()<<endl;

//    if(at.Open(demux.CopyAPara(), demux.sampleRate, demux.channels))
//    {
//        cout << "at.Open Sucessed!" ;
//        at.start();
//    } else {
//        cout << "at.Open Error!" << endl;
//    }

    if(vt.Open(demux.CopyVPara(), video, demux.width, demux.height))
    {
        cout << "vt.Open Sucessed!" << endl;
        //vt.start();
    } else {
        cout << "vt.Open Error!" << endl;
    }
}

void TestThread::run()
{
    cout << "test thread run! " <<endl;
    for (;;)
    {
        AVPacket *pkt = demux.Read();

        if (demux.IsAudio(pkt))
        {
            at.Push(pkt);
            /*adecode.Send(pkt);
            AVFrame *frame = adecode.Recv();
            int len = resample.Resample(frame, pcm);
            cout<<"Resample:"<<len<<" ";
            while (len > 0)
            {
                if (XAudioPlay::Get()->GetFree() >= len)
                {
                    XAudioPlay::Get()->Write(pcm, len);
                    break;
                }
                msleep(1);
            }*/
            //cout << "Audio:" << frame << endl;
        }
        else
        {
            vt.Push(pkt);
            vdecode.Send(pkt);
            AVFrame *frame = vdecode.Recv();
            video->Repaint(frame);
            msleep(40);
            cout << "Video:" << frame << endl;
        }
        if (!pkt)
        {
            demux.Seek(0);
            //break;
        }
    }
}
