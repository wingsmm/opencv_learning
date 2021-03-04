//
// Created by ZhangBo on 2020/4/8.
// Copyright (c) 2020 ZhangBo. All rights reserved.
//

#include "Day05.h"
#include <iostream>
#include <opencv2/opencv.hpp>

#include <iostream>
#include <opencv2/opencv.hpp>

using namespace cv;
using namespace std;

static string img1 = "/Users/wingsmm/Desktop/sources/image1.png";
static string img2 = "/Users/wingsmm/Desktop/sources/image2.jpeg";
static string dstimg = "/Users/wingsmm/Desktop/sources/1111.jpeg";

static int test1() {
    Mat mat_image_src = imread(img1);


    //调用的是API
//    Mat mat_element = getStructuringElement(MORPH_RECT, Size2i(10, 10));
//    Mat mat_image_dst;
//    morphologyEx(mat_image_src, mat_image_dst, MORPH_CLOSE, mat_element);
    //自己实现开运算
    Mat mat_element = getStructuringElement(MORPH_RECT, Size2i(10, 10));
    Mat mat_image_dst;
    //开运算->先进性腐蚀->膨胀
//    erode(mat_image_src, mat_image_dst, mat_element);
//    dilate(mat_image_dst, mat_image_dst, mat_element);
    //闭运算->先进行膨胀->腐蚀
//    dilate(mat_image_src, mat_image_dst, mat_element);
//    erode(mat_image_dst, mat_image_dst, mat_element);
    //形态学下梯度->先得到膨胀图->再得到腐蚀图->最后进行差值
    Mat mat_image_dst_dilate;
    dilate(mat_image_src, mat_image_dst_dilate, mat_element);
    Mat mat_image_dst_erode;
    erode(mat_image_src, mat_image_dst_erode, mat_element);
    mat_image_dst = mat_image_dst_dilate - mat_image_dst_erode;
    //其他一些处理，课后自己玩玩

    namedWindow("形态学滤波图片");
    imshow("形态学滤波图片", mat_image_dst);
    waitKey();
    return 0;
}


//第二点：漫水填充？
static int test2() {
    Mat mat_image_src = imread(img1);

    Rect rect;
    floodFill(mat_image_src,
              Point2i(50, 50),
              Scalar(155, 100, 255),
              &rect,
              Scalar(30, 30, 30),
              Scalar(30, 30, 30));

    namedWindow("形态学滤波图片");
    imshow("形态学滤波图片", mat_image_src);
    waitKey();
    return 0;
}

//图片高质量压缩代码
//图片压缩
//演示安卓平台，童鞋们课后演示iOS平台
static int test3() {
    //p图片参数
    int p[3];
    //图片类型
    p[0] = CV_IMWRITE_JPEG_QUALITY;
    //压缩比例
    p[1] = 90;
    p[2] = 0;
//    IplImage* image = cvLoadImage(img1);
//    cvSaveImage(dstimg, image, p);
    return 0;
}


//第四点：图片尺寸缩放->resize()函数->图片压缩方式
static int test4() {
    Mat mat_image_src = imread(img1);

    Mat mat_image_dst;
    resize(mat_image_src, mat_image_dst, Size2i(60, 50));

    imwrite(dstimg, mat_image_dst);

    namedWindow("图片");
    imshow("图片", mat_image_dst);
    waitKey();
    return 0;
}



//内容二：OpenCV开发->图像变换
//第一点：基于OpenCV边缘检测
static int test5() {
    //载入原图
    Mat srcImage = imread(img1);
    Mat dstImage, edge, grayImage;

    //【1】创建与src同类型和大小的矩阵(dst)
    dstImage.create( srcImage.size(), srcImage.type() );

    //【2】将原图像转换为灰度图像
    cvtColor(srcImage, grayImage, COLOR_BGR2GRAY);

    //【3】先用使用 3x3内核来降噪
    blur(grayImage, edge, Size(5,5) );

    //【4】运行Canny算子
    Canny(edge, edge, 3, 9,3 );

    //【5】显示效果图
    namedWindow("Canny边缘检测");
    imshow("Canny边缘检测", edge);
    waitKey();
    return 0;
}


//第二点：霍夫变换
static int test6() {
    //载入原图
    Mat mat_image_src = imread(img1);


    //进行边缘检测和转化为灰度图片
    Mat mat_image_edges;
    Canny(mat_image_src, mat_image_edges, 50, 100);
    Mat mat_image_dst;
    cvtColor(mat_image_edges, mat_image_dst, CV_GRAY2BGR);

    //进行霍夫线变换
    vector<Vec2f> lines;
    HoughLines(mat_image_edges, lines, 1, CV_PI/180, 150);

    for (size_t i = 0; i < lines.size(); i++) {
        float rho = lines[i][0];
        float theta = lines[i][1];

    }


    //【5】显示效果图
    namedWindow("Canny边缘检测");
    imshow("Canny边缘检测", mat_image_src);
    waitKey();
    return 0;
}

void Day05::test() {
    test4();
}
