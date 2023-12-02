#include "cameratest.h"

#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

static int test7() {
    //videocapture结构创建一个catture视频对象
    VideoCapture capture;
    //连接视频
    capture.open(0);
    if (!capture.isOpened()) {
        printf("could not load video data...\n");
        return -1;
    }
    int frames = capture.get(CAP_PROP_FRAME_COUNT);//获取视频针数目(一帧就是一张图片)
    double fps = capture.get(CAP_PROP_FPS);//获取每针视频的频率
    // 获取帧的视频宽度，视频高度
    Size size = Size(capture.get(CAP_PROP_FRAME_WIDTH), capture.get(CAP_PROP_FRAME_HEIGHT));
    cout << frames << endl;
    cout << fps << endl;
    cout << size << endl;
    // 创建视频中每张图片对象
    Mat frame;
    namedWindow("video-demo", WINDOW_AUTOSIZE);
    // 循环显示视频中的每张图片
    Mat edge;



    for (;;)
    {
        //将视频转给每一张张图进行处理
        capture >> frame;
        //省略对图片的处理
        //视频播放完退出
        if (frame.empty())break;
        imshow("video-src",frame);


        //获取结构元素
        Mat element = getStructuringElement(MORPH_RECT, Size(7, 7), Point(-1, -1));
        Mat image_dilate;

        ///dilate(frame, image_dilate, element, Point(-1, -1), 1);//膨胀
        erode(frame, image_dilate, element, Point(-1, -1), 1); //腐蚀
        imshow("image_dilate", image_dilate);

        //在视频播放期间按键退出
        if (waitKey(33) >= 0) break;
    }
    //释放
    capture.release();
    return 0;
}

static int test6() {
    //videocapture结构创建一个catture视频对象
    VideoCapture capture;
    //连接视频
    capture.open(0);
    if (!capture.isOpened()) {
        printf("could not load video data...\n");
        return -1;
    }
    int frames = capture.get(CAP_PROP_FRAME_COUNT);//获取视频针数目(一帧就是一张图片)
    double fps = capture.get(CAP_PROP_FPS);//获取每针视频的频率
    // 获取帧的视频宽度，视频高度
    Size size = Size(capture.get(CAP_PROP_FRAME_WIDTH), capture.get(CAP_PROP_FRAME_HEIGHT));
    cout << frames << endl;
    cout << fps << endl;
    cout << size << endl;
    // 创建视频中每张图片对象
    Mat frame;
    namedWindow("video-demo", WINDOW_AUTOSIZE);
    // 循环显示视频中的每张图片
    Mat edge;



    for (;;)
    {
        //将视频转给每一张张图进行处理
        capture >> frame;
        //省略对图片的处理
        //视频播放完退出
        if (frame.empty())break;
        imshow("video-src",frame);

        Mat bila_image;
        //bilateralFilter(frame, bila_image, 0, 100, 10, 4);
        pyrMeanShiftFiltering(frame, bila_image, 15, 30);
        imshow("bila_image", bila_image);

        //合并显示
        Mat mergeImage_bila = Mat::zeros(frame.rows, frame.cols * 2, frame.type());
        Rect left_rect(0, 0, frame.cols, frame.rows);
        Rect right_rect(frame.cols, 0, frame.cols, frame.rows);
        Mat left_roi = mergeImage_bila(left_rect);
        Mat right_roi = mergeImage_bila(right_rect);
        frame.copyTo(left_roi);
        bila_image.copyTo(right_roi);
        imshow("mergeImage_bila", mergeImage_bila);


        //在视频播放期间按键退出
        if (waitKey(33) >= 0) break;
    }
    //释放
    capture.release();
    return 0;
}

static int test5(){

    //videocapture结构创建一个catture视频对象
    VideoCapture capture;
    //连接视频
    capture.open(0);
    if (!capture.isOpened()) {
        printf("could not load video data...\n");
        return -1;
    }
    int frames = capture.get(CAP_PROP_FRAME_COUNT);//获取视频针数目(一帧就是一张图片)
    double fps = capture.get(CAP_PROP_FPS);//获取每针视频的频率
    // 获取帧的视频宽度，视频高度
    Size size = Size(capture.get(CAP_PROP_FRAME_WIDTH), capture.get(CAP_PROP_FRAME_HEIGHT));
    cout << frames << endl;
    cout << fps << endl;
    cout << size << endl;
    // 创建视频中每张图片对象
    Mat frame;
    namedWindow("video-demo", WINDOW_AUTOSIZE);
    // 循环显示视频中的每张图片
    Mat edge;



    for (;;)
    {
        //将视频转给每一张张图进行处理
        capture >> frame;
        //省略对图片的处理
        //视频播放完退出
        if (frame.empty())break;
        imshow("video-demo",frame);

        //检测边缘图像，并二值化
        /// Canny(frame, edge, 80, 180, 3, false);
        /// imshow("edge", edge);
        Mat edge, grayImage;    // 是一个是边缘 一个是灰度图
        cvtColor(frame, grayImage, COLOR_BGR2GRAY);//图片的二值画 五颜六色变成非黑即白呗
        imshow("gray", grayImage);
        blur(grayImage, edge, Size(3, 3));  // 降噪
        Canny(edge, edge, 3, 9, 3);//用Canny算子,用一个矩阵处理一下图片
        imshow("target", edge);    //显示图片,在名为"target"的窗口里


        //在视频播放期间按键退出
        if (waitKey(33) >= 0) break;
    }
    //释放
    capture.release();
    return 0;
}

static int test4(){

    VideoCapture videoCap(0);
    VideoWriter  videoWri;
    Mat frame;

    if( !videoCap.isOpened() ){
        cout << "open camera failed " << endl;
        return -1;
    }

    // read one frame
    videoCap >> frame;
    bool bIsColored = (frame.type() == CV_8UC3);
    cout << "isColor:" << bIsColored << endl;
    int nCodecFormat = VideoWriter::fourcc('M', 'J', 'P', 'G');//选择编码格式
    double fps = videoCap.get(CAP_PROP_FPS);//设置视频帧率
    string fileName = "video222.avi";//保存的文件名称
    videoWri.open( fileName, nCodecFormat, fps, frame.size(), bIsColored);


    /// loop to read each frame
    /// local camera, forever. please press esc to quit
    while(true){
        videoCap >> frame;
        imshow("camera", frame);

        // save.
        videoWri.write(frame);

        int key = waitKey(33);// ok
        if(key == 27){
            break;
        }

    }

    /// at the end
    videoCap.release();
    videoWri.release();

    return 0;
}

static int test3(){
        //videocapture结构创建一个catture视频对象
        VideoCapture capture;
        //连接视频
        capture.open(0); // cameraID: 0, 1, 2
        if (!capture.isOpened()) {
            printf("could not load video data...\n");
            return -1;
        }

        int frames = capture.get(CAP_PROP_FRAME_COUNT);//获取视频针数目(一帧就是一张图片)
        double fps = capture.get(CAP_PROP_FPS);//获取视频的频率
        // 获取帧的视频宽度，视频高度
        Size size = Size(capture.get(CAP_PROP_FRAME_WIDTH), capture.get(CAP_PROP_FRAME_HEIGHT));
        cout << "frames:" << frames << endl;
        cout << "fps:" << fps << endl;
        cout << "size:" << size << endl;
    /*
    frames:-1
    fps:30
    size:[640 x 480]
    */

        // 创建视频中每张图片对象
        Mat frame;
        namedWindow("video-demo", WINDOW_AUTOSIZE);
        // 循环显示视频中的每张图片
        for (;;)
        {
            //将视频转给每一张张图进行处理
            capture >> frame;
            //省略对图片的处理
            //视频播放完退出
            if (frame.empty())break;
            imshow("video-demo",frame);
            //在视频播放期间按键退出
            if (waitKey(33) >= 0) break;
        }
        //释放
        capture.release();
        return 0;
}

static int test2(){


        //videocapture结构创建一个catture视频对象
        VideoCapture capture;
        //连接视频
        capture.open("killer.mp4");

        if (!capture.isOpened()) {
            printf("could not load video data...\n");
            return -1;
        }
        int frames = capture.get(CAP_PROP_FRAME_COUNT);//获取视频针数目(一帧就是一张图片)
        double fps = capture.get(CAP_PROP_FPS);//获取每针视频的频率
        // 获取帧的视频宽度，视频高度
        Size size = Size(
                    capture.get(CAP_PROP_FRAME_WIDTH) ,
                    capture.get(CAP_PROP_FRAME_HEIGHT)
                    );
        cout << frames << endl;
        cout << fps << endl;
        cout << size << endl;

        //指定保存文件位置，编码器，帧率，宽高
        //ffmpeg
        VideoWriter videoWri;
        videoWri.open("ande_302_out003.mp4",
                      VideoWriter::fourcc('M','J','P','G'),
                      ///VideoWriter::fourcc('D','I','V','X'),
                      fps,
                      size);

        Mat frame, logpolar_frame;
        while(true){
            //将视频转给每一张张图进行处理
            capture >> frame;
            //省略对图片的处理
            //视频播放完退出
            if (frame.empty())break;
            imshow("video-input",frame);

            //随便使用一个图片处理函数都可以
            logPolar(
                        frame,
                        logpolar_frame,
                        Point2f(frame.cols/2,frame.rows/2),
                        40,
                        WARP_FILL_OUTLIERS);
            imshow("video-output",logpolar_frame);


            videoWri << logpolar_frame;
            //在视频播放期间按键退出
            if (waitKey(33) >= 0) break;

        }

        /// at the end
        videoWri.release();
        capture.release();
        return 0;
}

static int test1()
{

    /*
        1. VideoCapture
        2. open: url, index
        3. read
    */

    VideoCapture videoCap;
    videoCap.open("killer.mp4");

    if( !videoCap.isOpened() ){
        cout << "open video failed" << endl;
        return -1;
    }

    /// get: properties
    /// read, >>
    int frames = videoCap.get(CAP_PROP_FRAME_COUNT);//获取视频针数目(一帧就是一张图片)
    double fps = videoCap.get(CAP_PROP_FPS);//获取每针视频的频率
    // 获取帧的视频宽度，视频高度
    Size size = Size(videoCap.get(CAP_PROP_FRAME_WIDTH), videoCap.get(CAP_PROP_FRAME_HEIGHT));
    cout << frames << endl;
    cout << fps << endl;
    cout << size << endl;

    // 创建视频中每张图片对象
    Mat frame;
    //namedWindow("video-demo", WINDOW_AUTOSIZE);
    // 循环显示视频中的每张图片
    for (;;)
    {
        //将视频转给每一张张图进行处理
        videoCap >> frame;
        //省略对图片的处理
        //视频播放完退出
        if (frame.empty())break;
        imshow("video-demo",frame);
        //在视频播放期间按键退出
        if (waitKey(33) >= 0) break;
    }
    //释放
    /// at the end
    videoCap.release();

    return 0;


}

CameraTest::CameraTest()
{

}

void CameraTest::main()
{

//    // 读取图片
//    cv::Mat img = cv::imread("lena.png", cv::IMREAD_COLOR);
//    // 显示图片
//    cv::namedWindow("lena", cv::WINDOW_NORMAL);
//    cv::imshow("lena", img);

    test7();
}
