# OpenGL Assignment 10 Demo (Group Work)

This project is a C++ OpenGL (FreeGLUT) visual demonstration of the algorithms required in Assignment 10:

1. Subpixel Area Subdivision / Anti-aliasing concept
2. Catmull's Object Precision
3. A-buffer style transparency simulation

The application displays all three in one window using multiple viewports.

## Project Files

- main.cpp: Main OpenGL source code
- run_demo.bat: One-step build-and-run script for Windows

## Requirements

- Windows
- MSYS2 MinGW-w64 toolchain
- FreeGLUT library

Expected compiler path used by this project:

- C:/msys64/mingw64/bin/g++.exe

## Install Dependencies (MSYS2)

Open MSYS2 MinGW64 terminal and run:

```bash
pacman -S mingw-w64-x86_64-toolchain mingw-w64-x86_64-freeglut
```

## Quick Start (Simplest)

From PowerShell in this folder:

```powershell
.\run_demo.bat
```

This script will:

1. Compile main.cpp into main.exe
2. Run main.exe

## Manual Build and Run

Build:

```powershell
C:/msys64/mingw64/bin/g++.exe main.cpp -IC:/msys64/mingw64/include -LC:/msys64/mingw64/lib -o main.exe -lfreeglut -lopengl32 -lglu32
```

Run:

```powershell
.\main.exe
```

## Program Layout

- Left section: Two circles (jagged vs smooth edges)
- Top-right section: 3 overlapping rectangles (red front, blue middle, green back)
- Bottom-right section: Yellow pyramid behind a semi-transparent cube

## Keyboard Controls

- A: Toggle anti-aliasing
- T: Toggle transparency
- R: Toggle object rotation
- C: Randomize colors
- Z: Toggle depth testing
- O: Toggle Catmull draw order test mode
- X: Reset defaults
- H: Show/hide help overlay
- Esc: Exit program

## Notes for Demonstration

- Use Z and O together to explain depth precision and order dependence.
- Use T to show A-buffer style blending effect.
- Use A to compare jagged and smooth circle edges.
