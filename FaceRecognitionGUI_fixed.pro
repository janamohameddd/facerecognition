QT += core gui widgets
CONFIG += c++17
TARGET = FaceRecognitionGUI
TEMPLATE = app
QMAKE_CXXFLAGS += /Zc:__cplusplus

SOURCES += main.cpp mainwindow.cpp FaceRecognitionSystem.cpp
HEADERS += mainwindow.h FaceRecognitionSystem.h
FORMS = 

win32 {
    INCLUDEPATH += "C:/Qt/6.11.0/msvc2022_64/include"
    INCLUDEPATH += "C:/opencv_build/install/include"
    INCLUDEPATH += "C:/vcpkg-master/installed/x64-windows/include"
    LIBS += -L"C:/opencv_build/install/x64/vc17/lib" -lopencv_world4130
    LIBS += -L"C:/vcpkg-master/installed/x64-windows/lib"
}

DESTDIR = bin
