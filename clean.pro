QT += core gui widgets 
CONFIG += c++17 
TARGET = FaceRecognitionGUI 
TEMPLATE = app 
SOURCES += main.cpp mainwindow.cpp FaceRecognitionSystem.cpp 
HEADERS += mainwindow.h FaceRecognitionSystem.h 
FORMS = 
win32 { 
    INCLUDEPATH += "C:/opencv_build/install/include" 
    LIBS += -L"C:/opencv_build/install/x64/vc17/lib" -lopencv_world4130 
} 
DESTDIR = bin 
