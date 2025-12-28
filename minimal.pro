QT += core gui widgets
CONFIG += c++17
TARGET = FaceRecognitionGUI
TEMPLATE = app
QMAKE_CXXFLAGS += /Zc:__cplusplus

SOURCES += main.cpp
HEADERS += 
FORMS = 

win32 {
    INCLUDEPATH += "C:/Qt/6.11.0/msvc2022_64/include"
}

DESTDIR = bin
