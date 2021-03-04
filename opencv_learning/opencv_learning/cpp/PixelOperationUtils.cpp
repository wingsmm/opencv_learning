//
//  PixelOperationUtils.cpp
//  Dream_20171212_OpenCV_Mac_Test
//
//  Created by Dream on 2017/12/12.
//  Copyright © 2017年 Tz. All rights reserved.
//

#include "PixelOperationUtils.hpp"


//第1种方式：利用.ptr 和 []
void colorSpaceReduce_1(Mat &mat_image_src, int div){
    //行数
    int nl= mat_image_src.rows;
    //每行元素的总元素数量
    int nc= mat_image_src.cols * mat_image_src.channels();
    
    for (int j=0; j<nl; j++){
        uchar* data= mat_image_src.ptr<uchar>(j);
        for (int i=0; i<nc; i++){
            data[i]= data[i] / div * div;
        }
    }
}

//第2种方式：利用 .ptr 和 * ++
void colorSpaceReduce_2(Mat &mat_image_src, int div){
    //行数
    int nl= mat_image_src.rows;
    //每一行总元素数量
    int nc= mat_image_src.cols * mat_image_src.channels();
    
    for (int j=0; j<nl; j++){
        uchar* data= mat_image_src.ptr<uchar>(j);
        for (int i=0; i<nc; i++){
            *data = *data / div * div;
            data++;
        }
    }
}

//第3种方式：利用.ptr 和 * ++ 以及模操作
void colorSpaceReduce_3(Mat &mat_image_src, int div){
    //行数
    int nl= mat_image_src.rows;
    //每一行总元素数量
    int nc= mat_image_src.cols * mat_image_src.channels();
    
    for (int j=0; j<nl; j++){
        uchar* data= mat_image_src.ptr<uchar>(j);
        for (int i=0; i<nc; i++){
            int value = *data;
            *data = value - value % div;
            data++;
        }
    }
}

//第4种方式：利用.ptr 和 * ++ 以及位操作
void colorSpaceReduce_4(Mat &mat_image_src, int div){
    //行数
    int nl = mat_image_src.rows;
    //每一行总元素数量
    int nc = mat_image_src.cols * mat_image_src.channels();
    int n = static_cast<int>(log(static_cast<double>(div))/log(2.0));
    //掩码值
    //对于 div=16, mask= 0xF0
    uchar mask= 0xFF<<n;
    
    for (int j=0; j<nl; j++) {
        uchar* data= mat_image_src.ptr<uchar>(j);
        for (int i=0; i<nc; i++) {
            *data= *data & mask + div / 2;
            data++;
        }
    }
}

//第5中方式：利用指针算术运算
void colorSpaceReduce_5(Mat &mat_image_src, int div){
    int nl= mat_image_src.rows;
    int nc= mat_image_src.cols * mat_image_src.channels();
    int n= static_cast<int>(log(static_cast<double>(div))/log(2.0));
    //有效宽度
    MatStep step = mat_image_src.step;
    //掩码值:对于 div=16, mask= 0xF0
    uchar mask= 0xFF<<n;
    
    //获取指向图像缓冲区的指针
    uchar *data= mat_image_src.data;
    
    for (int j=0; j < nl; j++){
        for (int i=0; i<nc; i++){
            *(data+i)= *data&mask + div/2;
        }
        data+= step;
    }
}

//第6种方式：利用 .ptr 和 * ++以及位运算、image.cols * image.channels()
void colorSpaceReduce_6(Mat &mat_image_src, int div){
    int nl= mat_image_src.rows;
    int nc= mat_image_src.cols * mat_image_src.channels();
    int n= static_cast<int>(log(static_cast<double>(div))/log(2.0));
    uchar mask= 0xFF<<n;
    
    for (int j=0; j<nl; j++){
        uchar* data= mat_image_src.ptr<uchar>(j);
        for (int i=0; i<nc; i++){
            *data = *data & mask + div / 2;
            data++;
        }
    }
}

//第7种方式：利用.ptr 和 * ++ 以及位运算(continuous)
void colorSpaceReduce_7(Mat &mat_image_src, int div){
    int nl= mat_image_src.rows;
    int nc= mat_image_src.cols * mat_image_src.channels();
    if (mat_image_src.isContinuous()){
        //无填充像素
        nc= nc*nl;
        //为一维数列
        nl= 1;
    }
    
    int n = static_cast<int>(log(static_cast<double>(div))/log(2.0));
    uchar mask= 0xFF<<n;
    
    for (int j=0; j<nl; j++) {
        uchar* data= mat_image_src.ptr<uchar>(j);
        for (int i=0; i<nc; i++) {
            *data = *data & mask + div / 2;
            data++;
        }
    }
}

//第8种方式：利用 .ptr 和 * ++ 以及位运算 (continuous+channels)
void colorSpaceReduce_8(Mat &mat_image_src, int div){
    int nl= mat_image_src.rows;
    int nc= mat_image_src.cols;
    
    if (mat_image_src.isContinuous()){
        //无填充像素
        nc= nc*nl;
        // 为一维数组
        nl= 1;
    }
    
    int n= static_cast<int>(log(static_cast<double>(div))/log(2.0));
    uchar mask= 0xFF<<n;
    
    for (int j=0; j<nl; j++) {
        uchar* data= mat_image_src.ptr<uchar>(j);
        for (int i=0; i<nc; i++) {
            *data = *data & mask + div / 2;
            data++;
            *data = *data & mask + div / 2;
            data++;
            *data = *data & mask + div / 2;
            data++;
        }
    }
}

//第9种方式：利用Mat_ iterator
void colorSpaceReduce_9(Mat& mat_image_src, int div){
    Mat_<Vec3b>::iterator it= mat_image_src.begin<Vec3b>();
    Mat_<Vec3b>::iterator itend= mat_image_src.end<Vec3b>();
    for ( ; it!= itend; ++it) {
        (*it)[0]= (*it)[0]/div*div + div/2;
        (*it)[1]= (*it)[1]/div*div + div/2;
        (*it)[2]= (*it)[2]/div*div + div/2;
    }
}

//第10种方式：利用Mat_ iterator以及位运算
void colorSpaceReduce_10(Mat& mat_image_src, int div){
    //div必须是2的幂
    int n= static_cast<int>(log(static_cast<double>(div))/log(2.0));
    uchar mask= 0xFF<<n;
    
    // 获取迭代器
    Mat_<Vec3b>::iterator it= mat_image_src.begin<Vec3b>();
    Mat_<Vec3b>::iterator itend= mat_image_src.end<Vec3b>();
    
    //扫描所有元素
    for ( ; it!= itend; ++it){
        (*it)[0]= (*it)[0]&mask + div/2;
        (*it)[1]= (*it)[1]&mask + div/2;
        (*it)[2]= (*it)[2]&mask + div/2;
    }
}

//第11中方式：利用Mat Iterator_
void colorSpaceReduce_11(Mat& mat_image_src, int div){
    Mat_<Vec3b> cimage = mat_image_src;
    Mat_<Vec3b>::iterator it = cimage.begin();
    Mat_<Vec3b>::iterator itend = cimage.end();
    for ( ; it!= itend; it++) {
        (*it)[0]= (*it)[0]/div*div + div/2;
        (*it)[1]= (*it)[1]/div*div + div/2;
        (*it)[2]= (*it)[2]/div*div + div/2;
    }
}

//第12种方式：利用动态地址计算配合at
void colorSpaceReduce_12(Mat& mat_image_src, int div){
    int nl= mat_image_src.rows;
    int nc= mat_image_src.cols;
    
    for (int j=0; j<nl; j++){
        for (int i=0; i<nc; i++){
            mat_image_src.at<Vec3b>(j,i)[0] = mat_image_src.at<Vec3b>(j,i)[0]/div*div + div/2;
            mat_image_src.at<Vec3b>(j,i)[1] = mat_image_src.at<Vec3b>(j,i)[1]/div*div + div/2;
            mat_image_src.at<Vec3b>(j,i)[2] = mat_image_src.at<Vec3b>(j,i)[2]/div*div + div/2;
        }
    }
}

//第13中方式：利用图像的输入与输出
void colorSpaceReduce_13(const Mat& mat_image_src, Mat& mat_image_out, int div){
    int nl= mat_image_src.rows;
    int nc= mat_image_src.cols;
    mat_image_out.create(mat_image_src.rows,mat_image_src.cols,mat_image_src.type());
    //创建无像素填充的图像
    nc= nc*nl;
    //单维数组
    nl= 1;
    
    int n= static_cast<int>(log(static_cast<double>(div))/log(2.0));
    //掩码值
    uchar mask= 0xFF<<n;
    
    for (int j=0; j<nl; j++) {
        uchar* data= mat_image_out.ptr<uchar>(j);
        const uchar* idata= mat_image_src.ptr<uchar>(j);
        
        for (int i=0; i<nc; i++) {
            *data++= (*idata++)&mask + div/2;
            *data++= (*idata++)&mask + div/2;
            *data++= (*idata++)&mask + div/2;
        }
    }
}

//第14种方式：利用操作符重载
void colorSpaceReduce_14(Mat& mat_image_src, int div){
    int n= static_cast<int>(log(static_cast<double>(div))/log(2.0));
    uchar mask= 0xFF<<n;
    mat_image_src = (mat_image_src & Scalar(mask, mask, mask))+Scalar(div/2,div/2,div/2);
}
