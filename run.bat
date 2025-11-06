@echo off
title SocialNet Simulator
color 0B

cd /d "%~dp0"

REM Check if program is compiled
if not exist "socialnet.exe" (
    echo ================================================
    echo   Program not compiled yet!
    echo ================================================
    echo.
    echo Compiling now with g++...
    echo.
    g++ -std=c++11 -o socialnet.exe main.cpp 
    echo.
    echo [SUCCESS] Compilation successful!
    echo.
)

REM Clear screen and show header
cls
echo ================================================
echo        SocialNet Simulator
echo ================================================
echo.
echo Welcome! Enter commands below.
echo Type EXIT to quit
echo.
echo ------------------------------------------------
echo.

socialnet.exe
echo.
echo ------------------------------------------------
echo Program ended. Press any key to close...
pause >nul
