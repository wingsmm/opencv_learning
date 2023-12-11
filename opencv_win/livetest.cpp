#include "livetest.h"

#include <iostream>
#include <opencv2/opencv.hpp>
#include <iostream>

extern "C"
{
#include <libswscale/swscale.h>
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
}

using namespace std;
using namespace cv;

LiveTest::LiveTest()
{

}

int LiveTest::main()
{

    /*
        OpenCV4读取摄像头
         FFmpeg4的初始化工作
       循环读取摄像头帧并特效处理
       颜色空间转换
         H.264编码
       搭建直播服务器
       直播推流
    */

    /// nginx+rtmp:server
    const char * outUrl = "rtmp://127.0.0.1:1935/live/test123";

    ///1.OpenCV4读取摄像头
    VideoCapture videoCap(0);
    if( !videoCap.isOpened() ){
        cout << "open camera failed..." << endl;
        return -1;
    }
    /// Frame: BGR24
    Mat frame;
    double fps = videoCap.get(CAP_PROP_FPS);
    int inWidth = videoCap.get(CAP_PROP_FRAME_WIDTH);
    int inHeight = videoCap.get(CAP_PROP_FRAME_HEIGHT);
    cout << "width:" << inWidth << ",height:" << inHeight << endl;

    //    while(true){
    //        videoCap >> frame;
    //        imshow("camear", frame);

    //        int key = waitKey( (int)(1000.0/fps) );
    //        if(key == 27){
    //            break;
    //        }

    //    }




    ///2. FFmpeg4的初始化工作
    //注册所有的编解码器
    avcodec_register_all();

    //注册所有的封装器
    av_register_all();

    //注册所有网络协议
    avformat_network_init();

    /// 格式上下文、编解码上下文、......
    AVFormatContext *oc  = nullptr;    //output context
    AVCodecContext  *vc  = nullptr;    //video encoder
    AVFrame         *yuv = nullptr;    //Output Frame
    SwsContext      *vsc = nullptr;    //video color space conversion


    try {
        /// 颜色空间转换的初始化
        vsc = sws_getCachedContext(vsc,
                                   inWidth, inHeight, AV_PIX_FMT_BGR24,
                                   inWidth, inHeight, AV_PIX_FMT_YUV420P,
                                   SWS_BICUBIC,  // 尺寸变化使用算法
                                   0,0,0);

        if (!vsc)
        {
            cout << "sws_getCachedContext failed!" << endl;
            throw exception("sws_getCachedContext failed!");
        }



        /// AVFrame的初始化
        yuv = av_frame_alloc();
        yuv->format = AV_PIX_FMT_YUV420P;
        yuv->width = inWidth;
        yuv->height = inHeight;
        yuv->pts = 0;
        //分配yuv空间
        int ret = av_frame_get_buffer(yuv, 32);
        if (ret != 0)
        {
            char buf[1024] = { 0 };
            av_strerror(ret, buf, sizeof(buf) - 1);
            throw exception(buf);
        }



        /// 处理编解码器
        AVCodec * codec = avcodec_find_encoder(AV_CODEC_ID_H264);
        if(!codec){
            throw exception("Can`t find h264 encoder!");
        }

        vc = avcodec_alloc_context3(codec);
        if (!vc)
        {
            throw exception("avcodec_alloc_context3 failed!");
        }

        //c 配置编码器参数
        vc->flags |= AV_CODEC_FLAG_GLOBAL_HEADER; //全局参数
        vc->codec_id = codec->id;
        vc->thread_count = 4;

        vc->bit_rate = 500 * 1024 * 8;//压缩后每秒视频的bit位大小 500kB
        vc->width = inWidth;
        vc->height = inHeight;
        vc->time_base = { 1, (int)fps };
        vc->framerate = { (int)fps, 1 };

        //画面组的大小，多少帧一个关键帧
        /// vc->gop_size = (int)fps * 2;
        vc->gop_size = 5;
        vc->max_b_frames = 0;
        vc->pix_fmt = AV_PIX_FMT_YUV420P;

        //d 打开编码器上下文
        ret = avcodec_open2(vc, 0, 0);
        if (ret != 0)
        {
            char buf[1024] = { 0 };
            av_strerror(ret, buf, sizeof(buf) - 1);
            throw exception(buf);
        }
        cout << "avcodec_open2 success!" << endl;


        /// 输出流的初始化
        //a 创建输出封装器上下文
        ret = avformat_alloc_output_context2(&oc, nullptr,"flv", outUrl);
        if (ret != 0)
        {
            char buf[1024] = { 0 };
            av_strerror(ret, buf, sizeof(buf) - 1);
            throw exception(buf);
        }

        //b 添加视频流
        AVStream* vs = avformat_new_stream(oc, nullptr);
        if (!vs)
        {
            throw exception("avformat_new_stream failed");
        }
        vs->codecpar->codec_tag = 0;
        avcodec_parameters_from_context(vs->codecpar, vc);

        // dump
        // the last para is, 0:input; 1:output
        av_dump_format(oc, 0, outUrl, 1);


        ///打开rtmp 的网络输出IO
        ret = avio_open(&oc->pb, outUrl, AVIO_FLAG_WRITE);
        if (ret != 0)
        {
            char buf[1024] = { 0 };
            av_strerror(ret, buf, sizeof(buf) - 1);
            throw exception(buf);
        }

        /// write header
        ret = avformat_write_header(oc, 0);
        if (ret != 0)
        {
            char buf[1024] = { 0 };
            av_strerror(ret, buf, sizeof(buf) - 1);
            throw exception(buf);
        }



        /////// read each frame from camera......
        AVPacket packet;
        memset(&packet, 0, sizeof(AVPacket) );
        int vpts = 0;


        while(true){
            /// read ==> grab + retrieve
            if(!videoCap.grab()){
                continue;
            }
            if( ! videoCap.retrieve(frame)  ){
                continue;
            }
            imshow("src", frame);  //bgr

            // opencv.solving
            Mat element = getStructuringElement(MORPH_RECT, Size(3, 3), Point(-1, -1));
            Mat image_erode,image_erode0;
            erode(frame, image_erode0, element, Point(-1, -1), 1);			//腐蚀
            erode(image_erode0, image_erode, element, Point(-1, -1), 1);			//腐蚀
            imshow("image_erode", image_erode);


            ///rgb to yuv
            uint8_t* indata[AV_NUM_DATA_POINTERS] = {0};
            /// src data
            /// indata[0] = frame.data;
            indata[0] = image_erode.data;


            //一行（宽）数据的字节数
            int insize[AV_NUM_DATA_POINTERS] = { 0 };
            insize[0] = frame.cols * frame.elemSize();
            int h = sws_scale(vsc, indata, insize, 0, frame.rows, //源数据
                              yuv->data, yuv->linesize);
            if (h <= 0)
            {
                continue;
            }

            ///h264编码
            yuv->pts = vpts;
            vpts++;

            ret = avcodec_send_frame(vc, yuv);//libx264:encoding
            if (ret != 0)
                continue;

            ret = avcodec_receive_packet(vc, &packet);
            if (ret != 0 || packet.size > 0)
            {
                //cout << "*" << pack.size << flush;
            }
            else
            {
                continue;
            }

            //推流
            packet.pts = av_rescale_q(packet.pts, vc->time_base, vs->time_base);
            packet.dts = av_rescale_q(packet.dts, vc->time_base, vs->time_base);
            packet.duration = av_rescale_q(packet.duration, vc->time_base, vs->time_base);
            ret = av_interleaved_write_frame(oc, &packet);
            if (ret == 0)
            {
                cout << "#" << flush;
            }


            int key = waitKey(30);
            if(key == 27){//esc
                break;
            }

        }






    } catch (exception& ex) {
        if(videoCap.isOpened() ){
            videoCap.release();
        }

        if (vsc)
        {
            sws_freeContext(vsc);
            vsc = NULL;
        }

        if (vc)
        {
            avio_closep(&oc->pb);
            avcodec_free_context(&vc);
        }

        cerr << ex.what() << endl;
    }



    //////////////////////////////////
    /// at the end
    videoCap.release();


    return 0;
}
