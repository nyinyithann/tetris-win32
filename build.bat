@echo off
echo Building Tetris Win32...

REM Compile the project
cl /EHsc /W3 /D_UNICODE /DUNICODE /Fe:tetris.exe main.cpp tetris.cpp user32.lib gdi32.lib

if %ERRORLEVEL% EQU 0 (
    echo Build successful!
    echo Run tetris.exe to play the game.
) else (
    echo Build failed!
    exit /b 1
)
