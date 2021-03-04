//
// Created by ZhangBo on 2020/4/8.
// Copyright (c) 2020 ZhangBo. All rights reserved.
//

#include "Day01.h"

#include <opencv2/core/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <iostream>
#include <string>

using namespace cv;
using namespace std;

static string img1 = "/Users/wingsmm/Desktop/sources/image1.png";
static string img2 = "/Users/wingsmm/Desktop/sources/image2.jpeg";
static string dstimg = "/Users/wingsmm/Desktop/sources/1111.jpeg";

//案例一：测试用例
static int test1() {
    string imageName(img1);

    Mat image = imread(imageName.c_str(), IMREAD_COLOR);
    if (image.empty()) {
        cout << "Could not open or find the image" << std::endl;
        return -1;
    }
    namedWindow("Display window", WINDOW_AUTOSIZE);
    imshow("Display window", image);
    waitKey(0);

    return 0;
}

//案例二：两张图图片叠加
static int test2() {
    //注意事项：两张叠加，必需有一张图片>另外一张图片
    //类似于给我们图片打水印->常见常见
    //第一步：准备两种图片
    //imread函数：读取文件->返回一个Mat矩阵(是OpenCV框架最基本数据类型)
    Mat mat_image_src = imread(img1);
    Mat mat_image_dst = imread(img2);

    //第二步：创建叠加区域->开辟了一块内存空间
    Mat mat_roi = mat_image_src(Rect2i(0, 0, mat_image_dst.cols, mat_image_dst.rows));

    //第三步：图片叠加->加水印->合并之后覆盖原来的图片
    //参数一：第一个图片数组
    //参数二：第一个图片数组->权重
    //参数三：第二个图片数组
    //参数四：第二个图片数组->权重
    //参数五：权重和基础之上标量值
    //参数六：输出数组->输出目标
    //dst = src1*alpha + src2*beta + gamma;
    //伪代码：mat_roi * 0 + mat_image_dst * 1 + 0
    addWeighted(mat_roi, 0, mat_image_dst, 1, 0, mat_roi);

    //第四步：显示图片
    namedWindow("叠加图片");
    imshow("叠加图片", mat_image_src);

    //第五步：窗口暂停->等待状态
    waitKey();

    return 0;
}


////案例三：输出->图片叠加->新图片
static int test3() {
    //注意事项：两张叠加，必需有一张图片>另外一张图片
    //类似于给我们图片打水印->常见常见
    //第一步：准备两种图片
    //imread函数：读取文件->返回一个Mat矩阵(是OpenCV框架最基本数据类型)
    Mat mat_image_src = imread(img1);
    Mat mat_image_dst = imread(img2);

    //第二步：创建叠加区域->开辟了一块内存空间
    Mat mat_roi = mat_image_src(Rect2i(0, 0, mat_image_dst.cols, mat_image_dst.rows));

    //第三步：图片叠加->加水印->合并之后覆盖原来的图片
    //参数一：第一个图片数组
    //参数二：第一个图片数组->权重
    //参数三：第二个图片数组
    //参数四：第二个图片数组->权重
    //参数五：权重和基础之上标量值
    //参数六：输出数组->输出目标
    //dst = src1*alpha + src2*beta + gamma;
    //伪代码：mat_roi * 0 + mat_image_dst * 1 + 0
    addWeighted(mat_roi, 0, mat_image_dst, 1, 0, mat_roi);

    //第四步：输出图片
    imwrite(dstimg, mat_image_src);

    return 0;
}


void Day01::test() {
    test1();
}
