#include <GL/glut.h>
#include <cmath>

float waveShift = 0.0f;       // wave movement
float waveSpeed = 0.04f;      // animation speed
float waveHeight = 0.03f;     // wave height

// ------------------- DRAW WAVY WATER -------------------
void drawWater() {
    glColor3f(0.2f, 0.3f, 0.9f);

    glBegin(GL_POLYGON);
    for (float x = -1.0f; x <= 1.0f; x += 0.01f) {
        float y = -0.45f + sin(10*x + waveShift) * waveHeight;
        glVertex2f(x, y);
    }
    glVertex2f(1.0f, -1.0f);
    glVertex2f(-1.0f, -1.0f);
    glEnd();
}

// ------------------- DRAW PERFECT PAPER BOAT -------------------
void drawBoat() {
    // Main boat color
    glColor3f(1.0f, 0.9f, 0.3f);

    glBegin(GL_POLYGON);
        glVertex2f(-0.55f, -0.10f);   // left wing
        glVertex2f(0.95f, 0.30f);
        glVertex2f(0.55f, -0.10f);   // right wing
        glVertex2f( -0.0f,  0.40f);   // right fold
        glVertex2f( 0.0f,   -0.10f);   // top peak
        glVertex2f(-0.95f,  0.40f);   // left fold
    glEnd();



    // Fold lines
    glBegin(GL_LINES);
        glVertex2f(0.0f, 0.35f);  glVertex2f(0.0f, -0.10f);    // center fold
        glVertex2f(-0.55f, -0.10f); glVertex2f(0.0f, 0.10f);   // left fold
        glVertex2f( 0.55f, -0.10f); glVertex2f(0.0f, 0.10f);   // right fold
        glVertex2f(-0.95f, 0.10f); glVertex2f(0.25f, 0.10f);   // mid line
    glEnd();
}

// ------------------------ BD FLAG ------------------------
void drawFlag() {
    // stick
    glColor3f(0.4f, 0.2f, 0.1f);
    glBegin(GL_LINES);
        glVertex2f(0.0f, 0.35f);
        glVertex2f(0.0f, 0.65f);
    glEnd();

    // flag green
    glColor3f(0.0f, 0.45f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.65f);
        glVertex2f(0.38f, 0.65f);
        glVertex2f(0.38f, 0.50f);
        glVertex2f(0.0f, 0.50f);
    glEnd();

    // red circle
    glColor3f(1.0f, 0.0f, 0.0f);
    float cx = 0.19f, cy = 0.575f, r = 0.07f;

    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= 100; i++) {
            float t = 2 * 3.1416 * i / 100;
            glVertex2f(cx + r * cos(t), cy + r * sin(t));
        }
    glEnd();
}

// ----------------------- DISPLAY -----------------------
void display() {
    glClearColor(0.8f, 0.9f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    drawWater();
    drawBoat();
    drawFlag();

    glFlush();
}

// ----------------------- ANIMATION -----------------------
void timer(int) {
    waveShift += waveSpeed;       // move waves
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);  // 60 FPS
}

// ----------------------- MAIN -----------------------
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(900, 700);
    glutCreateWindow("Wavy River + Paper Boat + Bangladesh Flag Scene");

    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}
