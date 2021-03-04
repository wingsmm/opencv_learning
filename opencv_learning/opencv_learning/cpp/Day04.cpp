//
// Created by ZhangBo on 2020/4/8.
// Copyright (c) 2020 ZhangBo. All rights reserved.
//

#include "Day04.h"

#include <opencv2/core/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>

using namespace cv;
using namespace std;


static string img1 = "/Users/wingsmm/Desktop/sources/image1.png";
static string img2 = "/Users/wingsmm/Desktop/sources/image2.jpeg";
static string dstimg = "/Users/wingsmm/Desktop/sources/1111.jpeg";

//1、颜色通道分离->split()函数？
static int test1() {
    //第一步：加载一张图片
    Mat mat_image = imread(img1);

    //第二步：分离通道->字符串分隔
    //参数一：原始图片->RGB彩色图片->多通道
    //参数二：目标图片->数组
    vector<Mat> channels;
    split(mat_image, channels);

    //获取蓝色通道->单通道->灰度图片(图片亮度不一样，灰度层度不一样)
    Mat mat_image_blue = channels.at(0);
    //获取绿色通道
    Mat mat_image_green = channels.at(1);
    //获取红色通道
    Mat mat_image_red = channels.at(2);

    namedWindow("图片显示");
    imshow("图片显示", mat_image_red);
    waitKey();
    return 0;
}


//2、颜色通道合并->merge()函数？
static int test2() {
    //第一步：加载一张图片
    Mat mat_image = imread(img1);

    //第二步：分离通道->字符串分隔
    //参数一：原始图片->RGB彩色图片->多通道
    //参数二：目标图片->数组
    vector<Mat> channels;
    split(mat_image, channels);

    //获取蓝色通道->单通道->灰度图片(图片亮度不一样，灰度层度不一样)
    Mat mat_image_blue = channels.at(0);
    //获取绿色通道
    Mat mat_image_green = channels.at(1);
    //获取红色通道
    Mat mat_image_red = channels.at(2);

    //通道合并
    //参数一：原始数组->通道数组
    //参数二：合并出来之后新的图片->目标图片
    Mat mat_image_dst;
    merge(channels, mat_image_dst);

    namedWindow("图片显示");
    imshow("图片显示", mat_image_dst);
    waitKey();
    return 0;
}


//3、多通道图像混合？
//对两种图片进行叠加
//图片A->彩色图片
//图片B->彩色图片
//叠加->图片B是->图片B的某一个通道进行叠加
void channel(Mat& mat_image_src, Mat& mat_image_logo, int channelIndex){
    vector<Mat> channels;
    split(mat_image_src, channels);

    //获取指定通道
    //注意：是一个引用，mat_image_channel发生改变的时候，那么我们集合中元素也会发现改变
    Mat mat_image_channel = channels.at(channelIndex);

    //获取叠加区域->ROI->感兴趣区域
    Mat mat_image_roi = mat_image_channel(Rect2i(0, 0, mat_image_logo.cols, mat_image_logo.rows));

    //通过加权函数进行叠加图片
    addWeighted(mat_image_roi, 0, mat_image_logo, 1, 0, mat_image_roi);

    //并通道
    merge(channels, mat_image_src);
}

static int test3() {
    //第一步：加载一张图片
    Mat mat_image_src = imread(img1);
    //参数二：单通道
    Mat mat_image_logo = imread(img2, 0);

    channel(mat_image_src, mat_image_logo, 2);

    namedWindow("图片显示");
    imshow("图片显示", mat_image_src);
    waitKey();
    return 0;
}


//4、图像对比度和亮度值调整？
//4.1 什么是对比度？
//答案：对比度指的是一幅图像中明暗区域最亮的白和最暗的黑之间不同亮度层级的测量，差异范围越大代表对比越大，差异范围越小代表对比越小，好的对比率120:1就可容易地显示生动、丰富的色彩，当对比率高达300:1时，便可支持各阶的颜色。但对比率遭受和亮度相同的困境，现今尚无一套有效又公正的标准来衡量对比率，所以最好的辨识方式还是依靠使用者眼睛。
//4.2 如何计算对比度和亮度结果图片？
//公式：g(x) = a * f(x) + b;->标准对比度和亮度计算公式
//每一个像素点，每一个颜色值都需要按照这个公式进行计算
//g(x)->表示输出图片->结果图片(调整对比度和亮度之后的图片)
//a->表示对比度
//f(x)->表示原始图片
//b->表示亮度
//根据以上算法->推导出一个新的算法结构->获取像素点
//g(i, j) = a * f(i, j) + b;
//i表示第几行
//j表示第几列
//获取像素点
static int test4() {
    //第一步：加载一张图片
    Mat mat_image_src = imread(img1);

    int rows = mat_image_src.rows;
    int cols = mat_image_src.cols;
    //访问像素点->获取颜色值
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            mat_image_src.at<Vec3b>(i, j)[0] = mat_image_src.at<Vec3b>(i, j)[0];
            mat_image_src.at<Vec3b>(i, j)[1] = mat_image_src.at<Vec3b>(i, j)[1];
            mat_image_src.at<Vec3b>(i, j)[2] = mat_image_src.at<Vec3b>(i, j)[2];
        }
    }

    namedWindow("图片显示");
    imshow("图片显示", mat_image_src);
    waitKey();
    return 0;
}
//实现功能
static int test5() {
    //第一步：加载一张图片
    Mat mat_image_src = imread(img1);

    int rows = mat_image_src.rows;
    int cols = mat_image_src.cols;
    //访问像素点->获取颜色值
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            //g(i, j) = a * f(i, j) + b;
            //mat_image_src.at<Vec3b>(i, j)[0]->相当于g(i, j)
            //saturate_cast保证颜色值范围
            mat_image_src.at<Vec3b>(i, j)[0] = saturate_cast<uchar>(100 * 0.01 * mat_image_src.at<Vec3b>(i, j)[0] + 50);
            mat_image_src.at<Vec3b>(i, j)[1] = saturate_cast<uchar>(100 * 0.01 * mat_image_src.at<Vec3b>(i, j)[1] + 50);
            mat_image_src.at<Vec3b>(i, j)[2] = saturate_cast<uchar>(100 * 0.01 * mat_image_src.at<Vec3b>(i, j)[2] + 50);
        }
    }

    namedWindow("图片显示");
    imshow("图片显示", mat_image_src);
    waitKey();
    return 0;
}


//内容二：OpenCV开发->图像组件->imgproc组件（image process）
//第六点：线性滤波核心函数->案例
//1、方框滤波->boxFilter()函数
static int test6() {
    //第一步：加载一张图片
    Mat mat_image_src = imread(img1);

    //参数一：原始图片
    //参数二：目标图片
    //参数三：输出图片深度(位深度：8位、16位、24位、32位、64位等等...)
    //默认值：-1表示采用图片原始深度，类似于这个mat_image_src.depth()函数
    Mat mat_image_dst;
    //参数四：内"核"大小->Size2i(width, height)->一块区域->参照范围
    //参数五：Point2i(-1, -1)表示锚点（锚点：被平滑的那个点）
    //默认值就是Point2i(-1, -1)表示含义->如果这个值是负数，表示取"核"的中心点为锚点
    //例如：Size2i(10, 10)，那么参数五为Point2i(-1, -1)，结果我们的锚点为Point2i(5, 5)
    //参数六：bool值表示->默认值为true，表示内核是否被其他区域归一化
    //参数七：用于推断图像的外部像素某种边界模式->一般都是默认值
    boxFilter(mat_image_src, mat_image_dst, -1, Size2i(10, 10));

    namedWindow("图片显示");
    imshow("图片显示", mat_image_dst);
    waitKey();
    return 0;
}


//2、均值滤波->blur()函数
static int test7() {
    //第一步：加载一张图片
    Mat mat_image_src = imread(img1);

    //参数一：原始图片
    //参数二：目标图片
    Mat mat_image_dst;
    //参数三：内"核"大小->Size2i(width, height)->一块区域->参照范围
    //参数四：Point2i(-1, -1)表示锚点（锚点：被平滑的那个点）
    //默认值就是Point2i(-1, -1)表示含义->如果这个值是负数，表示取"核"的中心点为锚点
    //例如：Size2i(10, 10)，那么参数五为Point2i(-1, -1)，结果我们的锚点为Point2i(5, 5)
    //参数五：用于推断图像的外部像素某种边界模式->一般都是默认值
    blur(mat_image_src, mat_image_dst, Size2i(10, 10));

    namedWindow("图片显示");
    imshow("图片显示", mat_image_dst);
    waitKey();
    return 0;
}




//3、高斯滤波->GaussianBlur()函数
static int test8() {
    //第一步：加载一张图片
    Mat mat_image_src = imread(img1);

    //参数一：原始图片
    //参数二：目标图片
    Mat mat_image_dst;
    //参数三：内"核"大小->Size2i(width, height)->一块区域->参照范围
    //注意：核大小必需是奇数
    //例如：3、5、7、9、11、13、15...
    //参数四：高斯核函数在X方向上标准偏差
    //参数五：高斯核函数在Y方向上标准偏差
    //参数六：用于推断图像的外部像素某种边界模式->一般都是默认值
    GaussianBlur(mat_image_src, mat_image_dst, Size2i(15, 15), 0, 0);

    namedWindow("图片显示");
    imshow("图片显示", mat_image_dst);
    waitKey();
    return 0;
}


//第八点：非线性滤波->核心函数->案例
//1、中值滤波
static int test9() {
    //第一步：加载一张图片
    Mat mat_image_src = imread(img1);

    //参数一：原始图片
    //参数二：目标图片
    Mat mat_image_dst;
    //参数三：孔径的线性尺寸(注意：参数必需是大于等于1，并且是奇数，例如：3、5、7、9...)
    medianBlur(mat_image_src, mat_image_dst, 1);

    namedWindow("图片显示");
    imshow("图片显示", mat_image_dst);
    waitKey();
    return 0;
}


//2、双边滤波->美颜处理
static int test10() {
    //第一步：加载一张图片
    Mat mat_image_src = imread(img1);

    Mat mat_image_dst;
    //参数一：原始图片
    //参数二：目标图片
    //参数三(d)：表示过滤过程中每个像素邻域的直径，
    //如果这个值被设置为非正数，那么OpenCV框架会从第五个参数(sigmaSpace)计算出这个值
    //参数四(sigmaColor)：颜色空间滤波器的sigma值
    //这个参数值越大，就表明该像素邻域内有越宽广的颜色会被混合到一起
    //参数五(sigmaSpace)：坐标空间中滤波器的sigma值，坐标空间的标注方差。
    //它的值越大，意味着越远像素会相互影响，从而使更大的区域中足够相似的颜色获取相同的颜色。
    //当d>0时，d指定了领域大小且与sigmaSpace无关，否则，d正比于sigmaSpace
    //参数六：用于推断图像外部像素的某种边界模式，一般采用默认值
    //双边滤波算法->研究算法
    //一般图片->权衡调整->相对比较平均
    int value = 16;
    //折中选择
    bilateralFilter(mat_image_src, mat_image_dst, value, value * 2, value / 2);

    namedWindow("图片显示");
    imshow("图片显示", mat_image_dst);
    waitKey();
    return 0;
}



//第九点：形态学滤波
//1、膨胀：求局部最大值操作
static int test11() {
    //第一步：加载一张图片
    Mat mat_image_src = imread(img1);

    //参数一：核类型(样式)
    //MORPH_RECT:矩形
    //MORPH_CROSS:交叉形(十字架,"+")
    //MORPH_ELLIPSE:椭圆形
    //参数二：核大小
    Mat mat_element = getStructuringElement(MORPH_CROSS, Size2i(10, 10));

    Mat mat_image_dst;
    //参数一：原始图片
    //参数二：目标图片
    //参数三：核
    //参数四：锚的位置->默认位置Point2i(-1, -1)
    //参数五：迭代使用
    //例如：1表示调用一次dilate函数，2表示调用两次dilate函数，以此类推...
    //参数六：用于推断图像外部像素的某种边界模式，一般采用默认值
    dilate(mat_image_src, mat_image_dst, mat_element);

    namedWindow("图片显示");
    imshow("图片显示", mat_image_dst);
    waitKey();
    return 0;
}


//2、腐蚀：求局部最小值操作
int test12() {
    //第一步：加载一张图片
    Mat mat_image_src = imread(img1);
    
    //参数一：核类型(样式)
    //MORPH_RECT:矩形
    //MORPH_CROSS:交叉形(十字架,"+")
    //MORPH_ELLIPSE:椭圆形
    //参数二：核大小
    Mat mat_element = getStructuringElement(MORPH_ELLIPSE, Size2i(10, 10));
    
    Mat mat_image_dst;
    //参数一：原始图片
    //参数二：目标图片
    //参数三：核
    //参数四：锚的位置->默认位置Point2i(-1, -1)
    //参数五：迭代使用
    //例如：1表示调用一次dilate函数，2表示调用两次dilate函数，以此类推...
    //参数六：用于推断图像外部像素的某种边界模式，一般采用默认值
    erode(mat_image_src, mat_image_dst, mat_element);
    
    namedWindow("图片显示");
    imshow("图片显示", mat_image_dst);
    waitKey();
    return 0;
}

void Day04::test() {
    test11();
}
