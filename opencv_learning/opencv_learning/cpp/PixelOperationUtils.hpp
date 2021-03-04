//
//  PixelOperationUtils.hpp
//  Dream_20171212_OpenCV_Mac_Test
//
//  Created by Dream on 2017/12/12.
//  Copyright © 2017年 Tz. All rights reserved.
//

#ifndef PixelOperationUtils_hpp
#define PixelOperationUtils_hpp

#include <iostream>
#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
using namespace cv;
using namespace std;

#define NTESTS 14
#define NITERATIONS 20


//第1种方式：利用.ptr 和 []
void colorSpaceReduce_1(Mat &mat_image_src, int div = 64);

//第2种方式：利用 .ptr 和 * ++
void colorSpaceReduce_2(Mat &mat_image_src, int div = 64);

//第3种方式：利用.ptr 和 * ++ 以及模操作
void colorSpaceReduce_3(Mat &mat_image_src, int div = 64);

//第4种方式：利用.ptr 和 * ++ 以及位操作
void colorSpaceReduce_4(Mat &mat_image_src, int div = 64);

//第5中方式：利用指针算术运算
void colorSpaceReduce_5(Mat &mat_image_src, int div = 64);

//第6种方式：利用 .ptr 和 * ++以及位运算、image.cols * image.channels()
void colorSpaceReduce_6(Mat &mat_image_src, int div = 64);

//第7种方式：利用.ptr 和 * ++ 以及位运算(continuous)
void colorSpaceReduce_7(Mat &mat_image_src, int div = 64);

//第8种方式：利用 .ptr 和 * ++ 以及位运算 (continuous+channels)
void colorSpaceReduce_8(Mat &mat_image_src, int div = 64);

//第9种方式：利用Mat_ iterator
void colorSpaceReduce_9(Mat& mat_image_src, int div = 64);

//第10种方式：利用Mat_ iterator以及位运算
void colorSpaceReduce_10(Mat& mat_image_src, int div = 64);

//第11中方式：利用Mat Iterator_
void colorSpaceReduce_11(Mat& mat_image_src, int div = 64);

//第12种方式：利用动态地址计算配合at
void colorSpaceReduce_12(Mat& mat_image_src, int div = 64);

//第13中方式：利用图像的输入与输出
void colorSpaceReduce_13(const Mat& mat_image_src, Mat& mat_image_out, int div = 64);

//第14种方式：利用操作符重载
void colorSpaceReduce_14(Mat& mat_image_src, int div = 64);


#endif /* PixelOperationUtils_hpp */
