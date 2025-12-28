QT += core gui widgets
CONFIG += c++17
TARGET = FaceRecognitionGUI
TEMPLATE = app

QMAKE_CXXFLAGS += /Zc:__cplusplus

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    FaceRecognitionSystem.cpp

HEADERS += \
    mainwindow.h \
    FaceRecognitionSystem.h

FORMS =

win32 {
    # Qt includes - ABSOLUTE PATHS
    INCLUDEPATH += "C:/Qt/6.11.0/msvc2022_64/include"
    INCLUDEPATH += "C:/Qt/6.11.0/msvc2022_64/include/QtCore"
    INCLUDEPATH += "C:/Qt/6.11.0/msvc2022_64/include/QtGui"
    INCLUDEPATH += "C:/Qt/6.11.0/msvc2022_64/include/QtWidgets"

    # OpenCV includes
    INCLUDEPATH += "C:/opencv_build/install/include"
    INCLUDEPATH += "C:/opencv_build/install/include/opencv2"

    # vcpkg includes
    INCLUDEPATH += "C:/vcpkg-master/installed/x64-windows/include"

    # Library paths
    LIBS += -L"C:/opencv_build/install/x64/vc17/lib" -lopencv_world4130
    LIBS += -L"C:/vcpkg-master/installed/x64-windows/lib"

    # Debug vs Release
    CONFIG(debug, debug|release) {
        LIBS += -lopencv_world4130d
    }
}

DESTDIR = $$PWD/bin
OBJECTS_DIR = $$PWD/build/obj
MOC_DIR = $$PWD/build/moc
RCC_DIR = $$PWD/build/rcc
UI_DIR = $$PWD/build/ui

# Additional flags
QMAKE_CXXFLAGS += -std:c++17
