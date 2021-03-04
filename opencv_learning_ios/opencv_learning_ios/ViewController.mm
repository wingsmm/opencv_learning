//
//  ViewController.m
//  Dream_20171207_OpenCV_iOS_Demo
//
//  Created by Dream on 2017/12/7.
//  Copyright © 2017年 Tz. All rights reserved.
//

#import "ViewController.h"
#import "OpenCVImageUtils.h"

@interface ViewController ()
@property (weak, nonatomic) IBOutlet UIImageView *imageView;
@end

@implementation ViewController

- (void)viewDidLoad {
    [super viewDidLoad];
}

- (IBAction)clickNormal:(id)sender {
    _imageView.image = [UIImage imageNamed:@"image1.png"];
}

- (IBAction)clickMosaic:(id)sender {
    
    //1
//    UIImage* srcPath = [UIImage imageNamed:@"image1.png"];
//    UIImage* dstPath = [UIImage imageNamed:@"image2.jpeg"];
//    _imageView.image = [OpenCVImageUtils opencvImage:srcPath dst:dstPath];
    
    //2
    UIImage* srcPath = [UIImage imageNamed:@"image1.png"];
//    _imageView.image = [OpenCVImageUtils opencvImageErode:srcPath];
    _imageView.image = [OpenCVImageUtils opencvCanny:srcPath];

}


- (void)didReceiveMemoryWarning {
    [super didReceiveMemoryWarning];
    // Dispose of any resources that can be recreated.
}


@end
