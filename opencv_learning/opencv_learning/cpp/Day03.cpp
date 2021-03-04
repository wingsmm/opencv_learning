//
// Created by ZhangBo on 2020/4/8.
// Copyright (c) 2020 ZhangBo. All rights reserved.
//

#include "Day03.h"
#include <iostream>
#include <opencv2/core/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>

using namespace cv;
using namespace std;


static string img1 = "/Users/wingsmm/Desktop/sources/image1.png";
static string img2 = "/Users/wingsmm/Desktop/sources/image2.jpeg";
static string dstimg = "/Users/wingsmm/Desktop/sources/1111.jpeg";

#define WINDOWS_WIDTH 240

//绘制椭圆
void drawEllipse(Mat &mat_image, double angle) {
    //参数一：图片（画板）
    //参数二：中心点
    //参数三：轴大小（主轴大小）->半径
    //参数四：旋转角度
    //参数五：起始角度
    //参数六：结束角度
    //参数七：椭圆颜色
    //参数八：类型（如果小于表示实心圆、如果大于等于0表示空心圆）
    //如果这个大于0的，那么椭圆外围线大小
    ellipse(mat_image,
        Point2i(WINDOWS_WIDTH / 2, WINDOWS_WIDTH / 2),
        Size2i(WINDOWS_WIDTH / 4, WINDOWS_WIDTH / 16),
        angle,
        0,
        360,
        Scalar(0, 0, 255),
        -1);
}

//绘制圆
void drawCircle(Mat &mat_image, Point2i center) {
    //参数一：图片（画板）
    //参数二：中心点
    //参数三：半径
    //参数四：圆的颜色
    //参数五：类型（如果小于表示实心圆、如果大于等于0表示空心圆）
    //如果这个大于0的，那么圆外围线大小
    circle(mat_image, center, WINDOWS_WIDTH / 4, Scalar(0, 0, 255), 5);
}

static int test1() {

    //第一步：创建一张图片->空白图片
    Mat mat_image = Mat::zeros(WINDOWS_WIDTH, WINDOWS_WIDTH, CV_8UC3);
//    Mat mat_image(WINDOWS_WIDTH, WINDOWS_WIDTH, CV_8UC3, Scalar(255, 255, 255));

    //第二步：给我们的图绘制集合图形
//    drawEllipse(mat_image, 0);
    //第二步：绘制圆
    drawCircle(mat_image, Point2i(WINDOWS_WIDTH / 2, WINDOWS_WIDTH / 2));

    //第三步：显示图片
    namedWindow("图片");
    imshow("图片", mat_image);
    waitKey();
    return 0;
}


//内容三：访问图像像素
void colorSpaceReduce1(Mat &mat_image_in, Mat &mat_image_out, int div);

static int test2() {

    //第一步：创建一张图片->空白图片
    Mat mat_image_src = imread(img1);

    //第二步：按照原是图片创建一张新的图片
    Mat mat_image_dst;
    mat_image_dst.create(mat_image_src.rows,
        mat_image_src.cols,
        mat_image_src.type());

    //记录开始时间
    //getTickCount()函数表示：返回CPU自某个事件以来走过的时间周期数(纳秒，非常小的时间单位)
    //例如：电脑启动、电脑休眠等等...
    double time_start = static_cast<double>(getTickCount());

    //第三步：颜色空间缩减
    colorSpaceReduce1(mat_image_src, mat_image_dst, 24);

    //记录结束时间
    double time_end = static_cast<double>(getTickCount());
    //getTickFrequency()函数表示：返回CPU一秒钟所有的时间周期数，这样的话是不是我就能够按照秒单位计算出耗时
    double time = (time_end - time_start) / getTickFrequency();
    printf("耗时%f秒", time);


    //第三步：显示图片
    namedWindow("图片");
    imshow("图片", mat_image_dst);
    waitKey();
    return 0;
}


//第一类：指针访问
//耗时0.003235秒 = 3.235毫秒
void colorSpaceReduce1(Mat &mat_image_in, Mat &mat_image_out, int div) {
    mat_image_out = mat_image_in.clone();
    int rows = mat_image_out.rows;
    int cols = mat_image_out.cols;
    //通道数量->2种颜色，3种颜色（每一个像素点，有多少个颜色）
    int channels = mat_image_out.channels();
    //获取每一行元素个数->RGB个数
    int colsSize = cols * channels;

    //循环缩减颜色通道
    for (int i = 0; i < rows; i++) {
        //获取第i行->指针访问像素点
        uchar *data = mat_image_out.ptr<uchar>(i);
        for (int j = 0; j < colsSize; j++) {
            //指针位移
            //data[j]->表示一个颜色值
            //data[j] = 100
            //div = 24
            //data[j] = 100 / 24 * 24 = 96
            //data[j] = 96 + 24 / 2 = 108
            //这只是一个公式而已(随便你改)->想怎么玩就怎么玩->随心所欲
            data[j] = data[j] / div * div;
        }
    }
}


//第二类：迭代器访问->封装东西比较多(根据场景)
//耗时0.004958秒 = 4.958毫秒
void colorSpaceReduce2(Mat &mat_image_in, Mat &mat_image_out, int div) {
    mat_image_out = mat_image_in.clone();
    Mat_<Vec3b>::iterator it_start = mat_image_out.begin<Vec3b>();
    Mat_<Vec3b>::iterator it_end = mat_image_out.end<Vec3b>();

    //循环缩减颜色通道
    for (; it_start != it_end; it_start++) {
        //(*it_start)像素点
        //(*it_start)[0]：表示获取像素点值->蓝色->B值
        (*it_start)[0] = (*it_start)[0] / div * div;
        (*it_start)[1] = (*it_start)[1] / div * div;
        (*it_start)[2] = (*it_start)[2] / div * div;
    }
}


//第三类：动态地址计算
//耗时0.003782秒 = 3.782毫秒
void colorSpaceReduce3(Mat &mat_image_in, Mat &mat_image_out, int div) {
    mat_image_out = mat_image_in.clone();
    int rows = mat_image_out.rows;
    int cols = mat_image_out.cols;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            mat_image_out.at<Vec3b>(i, j)[0] = mat_image_out.at<Vec3b>(i, j)[0] / div * div;
            mat_image_out.at<Vec3b>(i, j)[1] = mat_image_out.at<Vec3b>(i, j)[1] / div * div;
            mat_image_out.at<Vec3b>(i, j)[2] = mat_image_out.at<Vec3b>(i, j)[2] / div * div;
        }
    }
}


//ROI感兴趣区域
static int test3() {

    //第一步：创建一张图片->空白图片
    Mat mat_image_src = imread(img1);
    Mat mat_image_logo = imread(img2);

    //第二步：灰度处理->加载一张灰度图片
    Mat mat_image_mask = imread(img2);

    //第三步：定义ROI区域
    //根据原始图片->得到src图片一块内存地址(指针)
    Mat mat_image_roi = mat_image_src(Rect2i(0, 0, mat_image_logo.cols, mat_image_logo.rows));

    //第三步：拷贝到ROI区域
    //参数一：ROI区域
    //参数二：需要填充图片(水印)
    mat_image_logo.copyTo(mat_image_roi, mat_image_mask);

    //第三步：显示图片
    namedWindow("图片");
    imshow("图片", mat_image_src);
    waitKey();
    return 0;
}


void Day03::test() {
    test2();
}
