#include <GL/freeglut.h>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <string>

const float kPi = 3.1415926f;

// Window size (updated in reshape).
int gWindowWidth = 1200;
int gWindowHeight = 700;

// Interaction states.
bool gAntiAliasingEnabled = true;
bool gTransparencyEnabled = true;
bool gDepthTestEnabled = true;
bool gRotateEnabled = false;
bool gHelpOverlayEnabled = true;
bool gReverseCatmullDrawOrder = false;

// Animation state.
float gRotationAngle = 0.0f;

// Colors that can be randomized with key 'c'.
// Default colors are exact red, blue, and green for the Catmull section.
float gRectFrontColor[3] = {1.0f, 0.0f, 0.0f}; // Red (front)
float gRectMidColor[3] = {0.0f, 0.0f, 1.0f};   // Blue (middle)
float gRectBackColor[3] = {0.0f, 1.0f, 0.0f};  // Green (back)

float gPyramidColor[3] = {1.0f, 1.0f, 0.0f};   // Yellow-ish
float gCubeColor[3] = {0.2f, 0.9f, 1.0f};      // Cyan-ish

void resetDefaults() {
    gAntiAliasingEnabled = true;
    gTransparencyEnabled = true;
    gDepthTestEnabled = true;
    gRotateEnabled = false;
    gHelpOverlayEnabled = true;
    gReverseCatmullDrawOrder = false;
    gRotationAngle = 0.0f;

    gRectFrontColor[0] = 1.0f;
    gRectFrontColor[1] = 0.0f;
    gRectFrontColor[2] = 0.0f;

    gRectMidColor[0] = 0.0f;
    gRectMidColor[1] = 0.0f;
    gRectMidColor[2] = 1.0f;

    gRectBackColor[0] = 0.0f;
    gRectBackColor[1] = 1.0f;
    gRectBackColor[2] = 0.0f;

    gPyramidColor[0] = 1.0f;
    gPyramidColor[1] = 1.0f;
    gPyramidColor[2] = 0.0f;

    gCubeColor[0] = 0.2f;
    gCubeColor[1] = 0.9f;
    gCubeColor[2] = 1.0f;
}

float randomColorChannel(float minValue = 0.2f, float maxValue = 1.0f) {
    float t = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
    return minValue + (maxValue - minValue) * t;
}

void randomizeColors() {
    gRectFrontColor[0] = randomColorChannel();
    gRectFrontColor[1] = randomColorChannel();
    gRectFrontColor[2] = randomColorChannel();

    gRectMidColor[0] = randomColorChannel();
    gRectMidColor[1] = randomColorChannel();
    gRectMidColor[2] = randomColorChannel();

    gRectBackColor[0] = randomColorChannel();
    gRectBackColor[1] = randomColorChannel();
    gRectBackColor[2] = randomColorChannel();

    gPyramidColor[0] = randomColorChannel();
    gPyramidColor[1] = randomColorChannel();
    gPyramidColor[2] = randomColorChannel();

    gCubeColor[0] = randomColorChannel();
    gCubeColor[1] = randomColorChannel();
    gCubeColor[2] = randomColorChannel();
}

void drawText2D(float x, float y, const std::string &text) {
    glRasterPos2f(x, y);
    for (std::string::size_type i = 0; i < text.size(); ++i) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}

const char *onOff(bool value) {
    return value ? "ON" : "OFF";
}

void set2DProjection(int w, int h) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, static_cast<double>(w), 0.0, static_cast<double>(h));
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void drawCircleOutline(float cx, float cy, float radius, int segments) {
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; ++i) {
        float theta = (2.0f * kPi * static_cast<float>(i)) / static_cast<float>(segments);
        float x = cx + radius * std::cos(theta);
        float y = cy + radius * std::sin(theta);
        glVertex2f(x, y);
    }
    glEnd();
}

void drawLeftSection(int x, int y, int w, int h) {
    glViewport(x, y, w, h);

    set2DProjection(w, h);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);

    // Section title.
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText2D(20.0f, h - 30.0f, "Subpixel Area Subdivision / Anti-aliasing");

    float leftCx = w * 0.30f;
    float rightCx = w * 0.70f;
    float cy = h * 0.53f;
    float radius = (w < h ? w : h) * 0.18f;

    // Left: jagged edges (always drawn with AA disabled).
    glDisable(GL_LINE_SMOOTH);
    glLineWidth(2.0f);
    glColor3f(1.0f, 0.85f, 0.2f);
    drawCircleOutline(leftCx, cy, radius, 40);
    drawText2D(leftCx - 60.0f, h * 0.20f, "Jagged Edges");

    // Right: smooth edges if AA toggle is ON.
    if (gAntiAliasingEnabled) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_LINE_SMOOTH);
        glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    } else {
        glDisable(GL_LINE_SMOOTH);
        glDisable(GL_BLEND);
    }

    glLineWidth(3.0f);
    glColor3f(0.2f, 1.0f, 0.7f);
    drawCircleOutline(rightCx, cy, radius, 140);
    drawText2D(rightCx - 60.0f, h * 0.20f, "Smooth Edges");

    // Restore state used by other sections.
    glDisable(GL_LINE_SMOOTH);
    glLineWidth(1.0f);
}

void drawRect(float x0, float y0, float x1, float y1, float z,
              float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex3f(x0, y0, z);
    glVertex3f(x1, y0, z);
    glVertex3f(x1, y1, z);
    glVertex3f(x0, y1, z);
    glEnd();
}

void drawTopRightSection(int x, int y, int w, int h) {
    glViewport(x, y, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(50.0, static_cast<double>(w) / static_cast<double>(h == 0 ? 1 : h), 0.1, 50.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (gDepthTestEnabled) {
        glEnable(GL_DEPTH_TEST);
    } else {
        glDisable(GL_DEPTH_TEST);
    }

    glDisable(GL_BLEND);

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -4.5f);

    // Same geometry, different draw order. With depth ON the result is stable;
    // with depth OFF it becomes order-dependent.
    if (!gReverseCatmullDrawOrder) {
        drawRect(-1.1f, -0.8f, 0.8f, 0.9f, -1.2f,
                 gRectBackColor[0], gRectBackColor[1], gRectBackColor[2]);

        drawRect(-0.7f, -1.0f, 1.2f, 0.7f, -0.6f,
                 gRectMidColor[0], gRectMidColor[1], gRectMidColor[2]);

        drawRect(-1.0f, -0.4f, 0.9f, 1.2f, 0.0f,
                 gRectFrontColor[0], gRectFrontColor[1], gRectFrontColor[2]);
    } else {
        drawRect(-1.0f, -0.4f, 0.9f, 1.2f, 0.0f,
                 gRectFrontColor[0], gRectFrontColor[1], gRectFrontColor[2]);

        drawRect(-0.7f, -1.0f, 1.2f, 0.7f, -0.6f,
                 gRectMidColor[0], gRectMidColor[1], gRectMidColor[2]);

        drawRect(-1.1f, -0.8f, 0.8f, 0.9f, -1.2f,
                 gRectBackColor[0], gRectBackColor[1], gRectBackColor[2]);
    }

    glPopMatrix();

    // Draw label in simple 2D overlay for this viewport.
    set2DProjection(w, h);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText2D(20.0f, h - 30.0f, "Catmull Object Precision");
    drawText2D(20.0f, h - 56.0f,
               std::string("Depth=") + onOff(gDepthTestEnabled) +
               "  DrawOrder=" + (gReverseCatmullDrawOrder ? "Front->Back" : "Back->Front"));
}

void drawPyramid(float size) {
    const float h = size;

    // Base.
    glBegin(GL_TRIANGLES);
    glVertex3f(0.0f, h, 0.0f);
    glVertex3f(-h, -h, h);
    glVertex3f(h, -h, h);

    glVertex3f(0.0f, h, 0.0f);
    glVertex3f(h, -h, h);
    glVertex3f(h, -h, -h);

    glVertex3f(0.0f, h, 0.0f);
    glVertex3f(h, -h, -h);
    glVertex3f(-h, -h, -h);

    glVertex3f(0.0f, h, 0.0f);
    glVertex3f(-h, -h, -h);
    glVertex3f(-h, -h, h);
    glEnd();
}

void drawSolidCube(float half) {
    glBegin(GL_QUADS);
    // Front
    glVertex3f(-half, -half, half);
    glVertex3f(half, -half, half);
    glVertex3f(half, half, half);
    glVertex3f(-half, half, half);

    // Back
    glVertex3f(-half, -half, -half);
    glVertex3f(-half, half, -half);
    glVertex3f(half, half, -half);
    glVertex3f(half, -half, -half);

    // Left
    glVertex3f(-half, -half, -half);
    glVertex3f(-half, -half, half);
    glVertex3f(-half, half, half);
    glVertex3f(-half, half, -half);

    // Right
    glVertex3f(half, -half, -half);
    glVertex3f(half, half, -half);
    glVertex3f(half, half, half);
    glVertex3f(half, -half, half);

    // Top
    glVertex3f(-half, half, -half);
    glVertex3f(-half, half, half);
    glVertex3f(half, half, half);
    glVertex3f(half, half, -half);

    // Bottom
    glVertex3f(-half, -half, -half);
    glVertex3f(half, -half, -half);
    glVertex3f(half, -half, half);
    glVertex3f(-half, -half, half);
    glEnd();
}

void drawBottomRightSection(int x, int y, int w, int h) {
    glViewport(x, y, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(55.0, static_cast<double>(w) / static_cast<double>(h == 0 ? 1 : h), 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (gDepthTestEnabled) {
        glEnable(GL_DEPTH_TEST);
    } else {
        glDisable(GL_DEPTH_TEST);
    }

    glPushMatrix();
    glTranslatef(0.0f, -0.2f, -6.0f);
    glRotatef(gRotationAngle, 0.0f, 1.0f, 0.0f);

    // Background object (yellow pyramid / triangle-like object).
    glPushMatrix();
    glTranslatef(-0.4f, -0.2f, -1.0f);
    glColor3f(gPyramidColor[0], gPyramidColor[1], gPyramidColor[2]);
    drawPyramid(1.1f);
    glPopMatrix();

    // Foreground object (semi-transparent cube).
    glPushMatrix();
    glTranslatef(0.6f, 0.0f, 0.5f);

    if (gTransparencyEnabled) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE); // Typical transparent pass behavior.
        glColor4f(gCubeColor[0], gCubeColor[1], gCubeColor[2], 0.35f);
    } else {
        glDisable(GL_BLEND);
        glDepthMask(GL_TRUE);
        glColor4f(gCubeColor[0], gCubeColor[1], gCubeColor[2], 1.0f);
    }

    drawSolidCube(1.0f);

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glPopMatrix();

    glPopMatrix();

    // Draw label in 2D overlay for this viewport.
    set2DProjection(w, h);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText2D(20.0f, h - 30.0f, "A-buffer with Transparency");
    drawText2D(20.0f, h - 56.0f, std::string("Transparency=") + onOff(gTransparencyEnabled));
}

void drawGlobalOverlay() {
    glViewport(0, 0, gWindowWidth, gWindowHeight);
    set2DProjection(gWindowWidth, gWindowHeight);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);

    // Section separators to make the 3-panel layout obvious.
    glColor3f(0.55f, 0.55f, 0.55f);
    glBegin(GL_LINES);
    glVertex2f(static_cast<float>(gWindowWidth / 2), 0.0f);
    glVertex2f(static_cast<float>(gWindowWidth / 2), static_cast<float>(gWindowHeight));
    glVertex2f(static_cast<float>(gWindowWidth / 2), static_cast<float>(gWindowHeight / 2));
    glVertex2f(static_cast<float>(gWindowWidth), static_cast<float>(gWindowHeight / 2));
    glEnd();

    if (!gHelpOverlayEnabled) {
        return;
    }

    glColor3f(1.0f, 1.0f, 1.0f);
    drawText2D(16.0f, 18.0f,
               std::string("Keys: [A] AntiAlias=") + onOff(gAntiAliasingEnabled) +
               "  [T] Transparency=" + onOff(gTransparencyEnabled) +
               "  [R] Rotate=" + onOff(gRotateEnabled) +
               "  [Z] Depth=" + onOff(gDepthTestEnabled));

    drawText2D(16.0f, 40.0f,
               std::string("      [O] Toggle Catmull Draw Order=") +
               (gReverseCatmullDrawOrder ? "Front->Back" : "Back->Front") +
               "  [C] Random Colors  [X] Reset  [H] Help  [Esc] Quit");
}

void display() {
    glClearColor(0.08f, 0.08f, 0.10f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    int leftW = gWindowWidth / 2;
    int rightW = gWindowWidth - leftW;
    int rightTopH = gWindowHeight / 2;
    int rightBottomH = gWindowHeight - rightTopH;

    // Left section takes full height.
    drawLeftSection(0, 0, leftW, gWindowHeight);

    // Top-right section.
    drawTopRightSection(leftW, rightBottomH, rightW, rightTopH);

    // Bottom-right section.
    drawBottomRightSection(leftW, 0, rightW, rightBottomH);

    // Global status and panel separators.
    drawGlobalOverlay();

    glutSwapBuffers();
}

void reshape(int w, int h) {
    gWindowWidth = (w > 1) ? w : 1;
    gWindowHeight = (h > 1) ? h : 1;
}

void keyboard(unsigned char key, int, int) {
    switch (key) {
    case 'a':
    case 'A':
        gAntiAliasingEnabled = !gAntiAliasingEnabled;
        break;

    case 't':
    case 'T':
        gTransparencyEnabled = !gTransparencyEnabled;
        break;

    case 'r':
    case 'R':
        gRotateEnabled = !gRotateEnabled;
        break;

    case 'c':
    case 'C':
        randomizeColors();
        break;

    case 'z':
    case 'Z':
        gDepthTestEnabled = !gDepthTestEnabled;
        break;

    case 'o':
    case 'O':
        gReverseCatmullDrawOrder = !gReverseCatmullDrawOrder;
        break;

    case 'x':
    case 'X':
        resetDefaults();
        break;

    case 'h':
    case 'H':
        gHelpOverlayEnabled = !gHelpOverlayEnabled;
        break;

    case 27: // ESC
        std::exit(0);
        break;

    default:
        break;
    }

    glutPostRedisplay();
}

void idle() {
    if (gRotateEnabled) {
        gRotationAngle += 0.25f;
        if (gRotationAngle >= 360.0f) {
            gRotationAngle -= 360.0f;
        }
    }

    glutPostRedisplay();
}

int main(int argc, char **argv) {
    std::srand(static_cast<unsigned>(std::time(0)));
    resetDefaults();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(gWindowWidth, gWindowHeight);
    glutCreateWindow("OpenGL Graphics Algorithms Demo");

    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutIdleFunc(idle);

    glutMainLoop();
    return 0;
}
