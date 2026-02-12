QT       += core gui
QT       += xlsx

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    RCore/rice.cpp \
    RCore/riceanalysis.cpp \
    RCore/rrect.cpp \
    RCore/rsetting.cpp \
    RImage/rimage.cpp \
    RImage/rimagebase.cpp \
    RImage/rimportimage.cpp \
    RWidget/imagecontroller.cpp \
    RWidget/imagecontrollers.cpp \
    RWidget/imageshow.cpp \
    RWidget/importimageshow.cpp \
    RWidget/importwidget.cpp \
    RWidget/rconsole.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    RCore/rice.hpp \
    RCore/riceanalysis.hpp \
    RCore/rrect.hpp \
    RCore/rsetting.hpp \
    RImage/rimage.hpp \
    RImage/rimagebase.hpp \
    RImage/rimportimage.hpp \
    RUtils/rexcelutils.h \
    RUtils/riceutils.h \
    RUtils/ropencvutils.h \
    RWidget/imagecontroller.hpp \
    RWidget/imagecontrollers.hpp \
    RWidget/imageshow.hpp \
    RWidget/importimageshow.hpp \
    RWidget/importwidget.hpp \
    RWidget/rconsole.hpp \
    mainwindow.hpp

FORMS += \
    RWidget/importwidget.ui \
    RWidget/mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

win32 {
INCLUDEPATH += D:\software\opencv\opencv\opencv-build\install\include
LIBS += D:\software\opencv\opencv\opencv-build\install\x64\mingw\bin\libopencv_*.dll
}
