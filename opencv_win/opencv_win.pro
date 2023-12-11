QT       += core gui
QT       += multimedia network opengl

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11 thread

HEADERS += \
    $$files($$PWD/XRtmpStreamer/*.h) \
     $$files($$PWD/Xplay/*.h) \
    cameratest.h \
    livetest.h \
    mainwindow.h \
    playtest.h \
    xrtmpstreamer.h

SOURCES += \
    $$files($$PWD/XRtmpStreamer/*.cpp) \
    $$files($$PWD/Xplay/*.cpp) \
    cameratest.cpp \
    livetest.cpp \
    main.cpp \
    mainwindow.cpp \
    playtest.cpp \
    xrtmpstreamer.cpp

FORMS += \
    Xplay/XPlay2.ui \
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
    Xplay/XPlay2.qrc \
    xrtmpstreamer.qrc

DISTFILES +=
