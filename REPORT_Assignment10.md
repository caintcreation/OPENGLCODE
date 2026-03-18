# Assignment 10 Report

## Course Work Context

This report documents the implementation for Group Assignment 2, Question 10:

- Subpixel Area Subdivision
- Catmull's Object Precision
- A-buffer Algorithm

The implementation was developed in C++ using OpenGL and FreeGLUT.

## Objective

To build one interactive OpenGL application that visually demonstrates the three algorithms in a single window, while supporting keyboard-based interaction and simple animation.

## Development Environment

- Language: C++
- Graphics API: OpenGL (fixed-function pipeline)
- Windowing Toolkit: FreeGLUT
- Compiler: g++ (MSYS2 MinGW-w64)
- Operating System: Windows

## Program Design

The application window is divided into three sections using glViewport:

1. Left Section: Subpixel Area Subdivision / Anti-aliasing
2. Top-right Section: Catmull's Object Precision
3. Bottom-right Section: A-buffer with Transparency

Double buffering (GLUT_DOUBLE), color buffer (GLUT_RGB), and depth buffer (GLUT_DEPTH) are enabled.

## Algorithm Demonstrations

### 1. Subpixel Area Subdivision / Anti-aliasing (Left Section)

Two circles are rendered side by side:

- Left circle: Drawn without line smoothing to show jagged edges.
- Right circle: Drawn with line smoothing and blending enabled to show smooth edges.

This demonstrates how anti-aliasing improves edge quality by reducing stair-step artifacts.

### 2. Catmull's Object Precision (Top-right Section)

Three overlapping rectangles are rendered at different depth values:

- Red rectangle in front
- Blue rectangle in the middle
- Green rectangle at the back

Depth testing ensures the correct visible surface appears in the final image. An additional draw-order toggle is included to show that with depth testing ON, visibility remains correct even when drawing order changes.

### 3. A-buffer Algorithm Simulation (Bottom-right Section)

A yellow pyramid is placed behind a semi-transparent cube. Transparency is simulated by:

- Enabling blending
- Using glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA)

The object behind remains visible through the cube, illustrating the transparency concept associated with A-buffer style compositing.

## Interaction and Animation

The application supports more than five interactions:

- A: Toggle anti-aliasing
- T: Toggle transparency
- R: Toggle 3D rotation animation
- C: Randomize colors
- Z: Toggle depth testing
- O: Toggle Catmull draw-order mode
- X: Reset scene defaults
- H: Show/hide help overlay
- Esc: Exit

Animation is implemented through glutIdleFunc by continuously updating the rotation angle when rotation is enabled.

## Implementation Notes

- Matrix stack management uses glPushMatrix and glPopMatrix in each section.
- reshape callback updates viewport sizing variables.
- Text labels are rendered in 2D overlays for each section.
- The design is intentionally simple and educational for classroom demonstration.

## Build and Run Instructions

### Required Libraries

- freeglut
- opengl32
- glu32

### Build Command

```powershell
C:/msys64/mingw64/bin/g++.exe main.cpp -IC:/msys64/mingw64/include -LC:/msys64/mingw64/lib -o main.exe -lfreeglut -lopengl32 -lglu32
```

### Run Command

```powershell
.\main.exe
```

### One-step Script

```powershell
.\run_demo.bat
```

## Conclusion

The final program successfully demonstrates all required parts of Assignment 10 in one integrated and interactive OpenGL window. The project meets the assignment requirements for visualization, animation, and keyboard-based interaction.
