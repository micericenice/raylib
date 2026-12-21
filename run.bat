@echo off
cmake --build build
if errorlevel 1 pause & exit /b
start "" "build\RaylibGame.exe"