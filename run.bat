@echo off
echo ============================================
echo        RUN FACE RECOGNITION GUI
echo ============================================
echo.

echo Closing any existing instance...
taskkill /f /im FaceRecognitionGUI.exe 2>nul
timeout /t 1 /nobreak >nul

echo Setting up environment...
set PATH=C:\Qt\6.11.0\msvc2022_64\bin;%PATH%
set PATH=C:\opencv_build\install\x64\vc17\bin;%PATH%

echo.
echo Starting application...
cd bin
start FaceRecognitionGUI.exe

echo.
echo If the window doesn't appear, check these common issues:
echo 1. DLLs missing - run windeployqt.exe
echo 2. Webcam not available
echo 3. OpenCV DLL not found
echo.
pause