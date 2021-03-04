//
// Created by ZhangBo on 2020/4/8.
// Copyright (c) 2020 ZhangBo. All rights reserved.
//

#include "ObjectDetection.h"


#include <opencv2/objdetect.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

#include <iostream>
#include <stdio.h>
using namespace cv;
using namespace std;

static string img1 = "/Users/wingsmm/Desktop/sources/image1.png";
static string img2 = "/Users/wingsmm/Desktop/sources/image2.jpeg";
static string dstimg = "/Users/wingsmm/Desktop/sources/1111.jpeg";


//全局变量
//级联分类器（检测和训练）
//人脸检测(文件路径)
static String face_cascade_name = "/Users/wingsmm/Desktop/sources/haarcascade_frontalface_alt.xml";
//眼睛检查(文件路径)
static String eyes_cascade_name = "/Users/wingsmm/Desktop/sources/haarcascade_eye_tree_eyeglasses.xml";


//函数头文件
void detectAndDisplay( Mat frame );


CascadeClassifier face_cascade;
CascadeClassifier eyes_cascade;
String window_name = "人脸检测";

//主程序入口
int test1( int argc,const char** argv ){
    
      
    
    VideoCapture capture(0);
    Mat frame;
    
    //第一步：加载级联
    //首先加载人脸
    if( !face_cascade.load( face_cascade_name ) ){
        printf("--(!)Error loading face cascade\n");
        return -1;
    };
    //再加载眼睛
    if( !eyes_cascade.load( eyes_cascade_name ) ){
        printf("--(!)Error loading eyes cascade\n");
        return -1;
    };

    //第二步：打开相机
    cv::CommandLineParser parser(argc, argv, "{@input||}{help h||}");
    string input = parser.get<string>("@input");
    if (parser.has("help")){
        return 0;
    }
    //开启摄像头
    if(input.empty()){
        capture.open(0);
    }else if( input.size() == 1 && isdigit(input[0]) ){
        capture.open(input[0] - '0');
    }else{
        capture.open(input);
    }
    //显示窗口
    namedWindow( "LK Demo", 1 );

    //第三步：处理每一帧相机数据
//    while ( capture.read(frame) ){
    while (1) {
        capture >> frame;
//        if( frame.empty() ){
//            printf(" --(!) No captured frame -- Break!");
//            break;
//        }
        
        //检查和显示
        detectAndDisplay( frame );
        
        //等待(睡眠)
        char c = (char)waitKey(5);
        if( c == 27 ) {
            break;
        }
    }
    return 0;
}

/**
 * @function detectAndDisplay
 */
void detectAndDisplay( Mat frame ){
    std::vector<Rect> faces;
    Mat frame_gray;
    
    cvtColor( frame, frame_gray, COLOR_BGR2GRAY );
    equalizeHist( frame_gray, frame_gray );
    
    //-- Detect faces
    face_cascade.detectMultiScale( frame_gray, faces, 1.1, 2, 0, Size(80, 80) );
    
    for( size_t i = 0; i < faces.size(); i++ ){
        Mat faceROI = frame_gray( faces[i] );
        std::vector<Rect> eyes;
        
        //-- In each face, detect eyes
        eyes_cascade.detectMultiScale( faceROI, eyes, 1.1, 2, 0 |CASCADE_SCALE_IMAGE, Size(30, 30) );
        if( eyes.size() == 2){
            //-- Draw the face
            Point center( faces[i].x + faces[i].width/2, faces[i].y + faces[i].height/2 );
            ellipse( frame, center, Size( faces[i].width/2, faces[i].height/2 ), 0, 0, 360, Scalar( 255, 0, 0 ), 2, 8, 0 );
            
            for( size_t j = 0; j < eyes.size(); j++ ){ //-- Draw the eyes
                Point eye_center( faces[i].x + eyes[j].x + eyes[j].width/2, faces[i].y + eyes[j].y + eyes[j].height/2 );
                int radius = cvRound( (eyes[j].width + eyes[j].height)*0.25 );
                circle( frame, eye_center, radius, Scalar( 255, 0, 255 ), 3, 8, 0 );
            }
        }
    }
    //-- Show what you got
    imshow( window_name, frame );
}



void ObjectDetection::test( int argc,const char** argv ) {
    test1(argc, argv);
}
