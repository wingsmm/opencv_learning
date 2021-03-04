//
// Created by ZhangBo on 2020/4/8.
// Copyright (c) 2020 ZhangBo. All rights reserved.
//

#include "Day02.h"

#include <opencv2/core/core.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <iostream>
#include <string>

using namespace cv;
using namespace std;


static string img1 = "/Users/wingsmm/Desktop/sources/image1.png";
static string img2 = "/Users/wingsmm/Desktop/sources/image2.jpeg";
static string dstimg = "/Users/wingsmm/Desktop/sources/1111.jpeg";

////案例一：图片腐蚀效果？
static int test1() {

    //第一步：加载图片
    Mat mat_image_src = imread(img1);

    //第二步：进行腐蚀操作
    //参数一：腐蚀类型->矩形方式
    //参数二：腐蚀大小->范围(腐蚀单位大小)->腐蚀程度大小
    Mat mat_element = getStructuringElement(MORPH_RECT, Size(5, 5));
    //开始腐蚀
    Mat mat_image_dst;
    //参数一：原始图片
    //参数二：腐蚀之后的图片
    //参数三：腐蚀范围
    erode(mat_image_src, mat_image_dst, mat_element);

    //第三步：显示图片
    imshow("图片腐蚀", mat_image_dst);
    waitKey();
    return 0;
}


////案例二：图片模糊效果？
static int test2() {

    //第一步：加载图片
    Mat mat_image_src = imread(img1);

    Mat mat_image_dst;
    blur(mat_image_src, mat_image_dst, Size(10, 10));

    //第三步：显示图片
    imshow("图片腐蚀", mat_image_dst);
    waitKey();
    return 0;
}


////案例三：图片边缘检测->图片轮廓
static int test3() {

    //第一步：加载图片
    Mat mat_image_src = imread(img1);

    //创建和mat_image_src同样大小的OpenCV图片(Mat)
    Mat mat_image_dst;
    mat_image_dst.create(mat_image_src.size(), mat_image_src.type());

    //将图片进行灰度处理
    Mat mat_image_gray;
    cvtColor(mat_image_src, mat_image_gray, COLOR_BGR2GRAY);

    //使用3*3内核来降噪处理
    Mat mat_image_edge;
    blur(mat_image_gray, mat_image_edge, Size(3, 3));

    //进行Canny算子处理
    Canny(mat_image_edge, mat_image_edge, 3, 9, 3);

    //第三步：显示图片
    imshow("图片腐蚀", mat_image_edge);
    waitKey();
    return 0;
}


//基本数据结构学习
static int test4() {

    //第一步：加载图片
    Mat mat_image_src = imread(img1);
//    Mat mat_image_dst(mat_image_src.rows, mat_image_src.cols, CV_8UC3);
//    Mat mat_image_dst(Size(mat_image_src.rows, mat_image_src.cols), CV_8UC3);
//    Mat mat_image_dst(200, 200, CV_8UC3, Scalar(255, 0, 0));
//    Mat mat_image_dst(Size(300, 300), CV_8UC3, Scalar(255, 0, 0));
//    Mat mat_image_dst(mat_image_src);
//    Mat mat_image_dst(mat_image_src, Rect(0, 0, 100, 100));

//    Mat mat_image_dst = mat_image_src;

//    mat_image_src.create(100, 100, mat_image_src.type());

//    Mat mat(100, 100, CV_8UC3, Scalar(0, 0, 255));
//    //缩小图片尺寸->开辟一块内存空间
//    mat.create(50, 50, CV_8UC(3));

//    Mat mat = Mat::eye(100, 100, CV_64F);
//    Mat mat = Mat::ones(100, 100, CV_64F);
//    Mat mat = Mat::zeros(100, 100, CV_64F);

//    Mat mat = (Mat_<int>(2, 2) << 100, 255, -1, 0);


//    Mat mat_image_clone = mat_image_src.clone();
//    Mat mat_image_clone;
//    mat_image_src.copyTo(mat_image_clone);


//    //二维点
//    Point2f p2f(100, 100);
//    //三维点
//    Point3f p3f(100, 100, 100);

    //颜色值表示
    Scalar(0, 0, 255);
    Size(100, 100);

    //第三步：显示图片
//    imshow("显示图片", mat_image_clone);
    waitKey();
    return 0;
}


void Day02::test() {
    test2();
}
