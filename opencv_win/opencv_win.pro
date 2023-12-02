QT       += core gui
QT       += multimedia network
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11
CONFIG += thread

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    XRtmpStreamer/XAudioRecord.cpp \
    XRtmpStreamer/XBilateralFilter.cpp \
    XRtmpStreamer/XController.cpp \
    XRtmpStreamer/XData.cpp \
    XRtmpStreamer/XDataThread.cpp \
    XRtmpStreamer/XFilter.cpp \
    XRtmpStreamer/XMediaEncode.cpp \
    XRtmpStreamer/XRtmp.cpp \
    XRtmpStreamer/XVideoCapture.cpp \
    cameratest.cpp \
    livetest.cpp \
    main.cpp \
    mainwindow.cpp \
    xrtmpstreamer.cpp

HEADERS += \
    XRtmpStreamer/XAudioRecord.h \
    XRtmpStreamer/XBilateralFilter.h \
    XRtmpStreamer/XController.h \
    XRtmpStreamer/XData.h \
    XRtmpStreamer/XDataThread.h \
    XRtmpStreamer/XFilter.h \
    XRtmpStreamer/XMediaEncode.h \
    XRtmpStreamer/XRtmp.h \
    XRtmpStreamer/XVideoCapture.h \
    cameratest.h \
    livetest.h \
    mainwindow.h \
    xrtmpstreamer.h

FORMS += \
    mainwindow.ui \
    xrtmpstreamer.ui

# 头文件、库文件
INCLUDEPATH += $$PWD/opencv4_64/include
DEPENDPATH  += $$PWD/opencv4_64/include
#LIBS += -L$$PWD/opencv4_64/lib/ -lopencv_world410d
LIBS += $$PWD/opencv4_64/lib/opencv_world410d.lib

INCLUDEPATH += $$PWD/FFmpeg431dev64/include

LIBS += $$PWD/FFmpeg431dev64/lib/avcodec.lib  \
        $$PWD/FFmpeg431dev64/lib/avdevice.lib  \
        $$PWD/FFmpeg431dev64/lib/avfilter.lib  \
        $$PWD/FFmpeg431dev64/lib/avformat.lib  \
        $$PWD/FFmpeg431dev64/lib/avutil.lib  \
        $$PWD/FFmpeg431dev64/lib/swresample.lib  \
        $$PWD/FFmpeg431dev64/lib/swscale.lib

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    xrtmpstreamer.qrc
