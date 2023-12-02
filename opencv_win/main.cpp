
#include <QApplication>
#include <iostream>
#include <opencv2/opencv.hpp>

//#include "mainwindow.h"

using namespace std;


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
//    MainWindow w;
//    w.show();


    // 读取图片
    cv::Mat img = cv::imread("lena.png", cv::IMREAD_COLOR);
    // 显示图片
    cv::namedWindow("lena", cv::WINDOW_NORMAL);
    cv::imshow("lena", img);
    return a.exec();

}
