@echo off
echo ============================================
echo        FACE RECOGNITION GUI BUILDER
echo ============================================
echo.

echo Step 1: Kill running processes...
taskkill /f /im FaceRecognitionGUI.exe 2>nul
taskkill /f /im nmake.exe 2>nul
echo Waiting for cleanup...
timeout /t 2 /nobreak >nul

echo.
echo Step 2: Clean old files...
rmdir /s /q build 2>nul
rmdir /s /q bin 2>nul
del Makefile 2>nul
del .qmake.stash 2>nul
del *.pro.user 2>nul

echo.
echo Step 3: Run qmake...
"C:\Qt\6.11.0\msvc2022_64\bin\qmake.exe"
if errorlevel 1 (
    echo ERROR: qmake failed!
    pause
    exit /b 1
)

echo.
echo Step 4: Build with nmake...
nmake
if errorlevel 1 (
    echo ERROR: Build failed!
    echo.
    echo Trying alternative: Build release only...
    nmake release
    if errorlevel 1 (
        echo BUILD FAILED!
        pause
        exit /b 1
    )
)

echo.
echo Step 5: Check if executable was created...
if exist bin\FaceRecognitionGUI.exe (
    echo SUCCESS! Executable created.
    echo Size: 
    dir bin\FaceRecognitionGUI.exe | find "FaceRecognitionGUI.exe"
) else (
    echo ERROR: No executable created!
    pause
    exit /b 1
)

echo.
echo ============================================
echo        BUILD COMPLETE
echo ============================================
echo.
pause