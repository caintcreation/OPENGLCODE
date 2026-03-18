@echo off
setlocal

set GPP=C:\msys64\mingw64\bin\g++.exe
set SRC=main.cpp
set OUT=main.exe

REM Ensure MSYS2 runtimes are used first to avoid DLL conflicts from other MinGW installs.
set "PATH=C:\msys64\mingw64\bin;C:\msys64\usr\bin;%PATH%"

if not exist "%GPP%" (
    echo ERROR: Compiler not found at "%GPP%"
    echo Install MSYS2 and MinGW-w64, then try again.
    exit /b 1
)

echo Building %SRC%...
"%GPP%" "%SRC%" -IC:/msys64/mingw64/include -LC:/msys64/mingw64/lib -o "%OUT%" -lfreeglut -lopengl32 -lglu32
if errorlevel 1 (
    echo.
    echo Build failed.
    pause
    exit /b 1
)

echo Running %OUT%...
"%OUT%"
if errorlevel 1 (
    echo.
    echo Program exited with an error.
    pause
    exit /b 1
)

endlocal
