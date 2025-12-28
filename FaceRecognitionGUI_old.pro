QT += core gui widgets
CONFIG += c++17
TARGET = FaceRecognitionGUI
TEMPLATE = app
SOURCES += main.cpp mainwindow.cpp FaceRecognitionSystem.cpp
HEADERS += mainwindow.h FaceRecognitionSystem.h

# Library paths
win32 {
    LIBS += -L"C:/Qt/6.11.0/msvc2022_64/lib"
    LIBS += -lQt6Widgets -lQt6Gui -lQt6Core
    LIBS += "C:/opencv_build/install/x64/vc17/lib/opencv_world4130.lib"
    INCLUDEPATH += C:/Qt/6.11.0/msvc2022_64/include
    INCLUDEPATH += C:/opencv_build/install/include
    INCLUDEPATH += C:/vcpkg-master/installed/x64-windows/include
}

DEFINES += _CRT_SECURE_NO_WARNINGS

# Output directories
DESTDIR = $$PWD/bin
OBJECTS_DIR = $$PWD/build/obj
MOC_DIR = $$PWD/build/moc
RCC_DIR = $$PWD/build/rcc
UI_DIR = $$PWD/build/ui
