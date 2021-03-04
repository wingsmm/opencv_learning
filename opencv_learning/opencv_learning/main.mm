//
//  main.m
//  opencv_learning
//
//  Created by ZhangBo on 2020/4/8.
//  Copyright © 2020 ZhangBo. All rights reserved.
//

#import <Cocoa/Cocoa.h>
#include <iostream>
#import "ObjectDetection.h"



int main(int argc, const char * argv[]) {
    
    ObjectDetection::test(argc, argv);
    
    return 0;
    @autoreleasepool {
    }
    return NSApplicationMain(argc, argv);
}
