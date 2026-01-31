#include <GL/glut.h>
#include <cmath>

float waveShift = 0.0f;
float waveSpeed = 0.04f;
float waveHeight = 0.03f;

float boatX = -1.2f;
float boatSpeed = 0.002f;

void drawWater() {
    glColor3f(0.2f, 0.3f, 0.9f);

    glBegin(GL_POLYGON);
    for (float x = -1.0f; x <= 1.0f; x += 0.01f) {
        float y = -0.45f + sin(10 * x + waveShift) * waveHeight;
        glVertex2f(x, y);
    }
    glVertex2f(1.0f, -1.0f);
    glVertex2f(-1.0f, -1.0f);
    glEnd();
}
void drawBoat(float waveY) {
    float scale = 0.6f;
    float yOffset = waveY;

    glColor3f(1.0f, 0.9f, 0.3f);

    glBegin(GL_POLYGON);
        glVertex2f(-0.55f * scale, -0.10f * scale + yOffset);
        glVertex2f(0.95f * scale, 0.30f * scale + yOffset);
        glVertex2f(0.55f * scale, -0.10f * scale + yOffset);
        glVertex2f(-0.0f * scale, 0.40f * scale + yOffset);
        glVertex2f(0.0f * scale, -0.10f * scale + yOffset);
        glVertex2f(-0.95f * scale, 0.40f * scale + yOffset);
    glEnd();


    glBegin(GL_LINES);
        glVertex2f(0.0f * scale, 0.35f * scale + yOffset);
        glVertex2f(0.0f * scale, -0.10f * scale + yOffset);

        glVertex2f(-0.55f * scale, -0.10f * scale + yOffset);
        glVertex2f(0.0f * scale, 0.10f * scale + yOffset);

        glVertex2f(0.55f * scale, -0.10f * scale + yOffset);
        glVertex2f(0.0f * scale, 0.10f * scale + yOffset);

        glVertex2f(-0.95f * scale, 0.10f * scale + yOffset);
        glVertex2f(0.25f * scale, 0.10f * scale + yOffset);
    glEnd();
}


void drawFlag(float waveY) {
    float boatScale = 0.6f;
    float yOffset = waveY;


    glColor3f(0.4f, 0.2f, 0.1f);
    glBegin(GL_LINES);
        glVertex2f(0.0f * boatScale, 0.40f * boatScale + yOffset);
        glVertex2f(0.0f * boatScale, 0.65f * boatScale + yOffset);
    glEnd();


    glColor3f(0.0f, 0.45f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f * boatScale, 0.65f * boatScale + yOffset);
        glVertex2f(0.38f * boatScale, 0.65f * boatScale + yOffset);
        glVertex2f(0.38f * boatScale, 0.50f * boatScale + yOffset);
        glVertex2f(0.0f * boatScale, 0.50f * boatScale + yOffset);
    glEnd();


    glColor3f(1.0f, 0.0f, 0.0f);
    float cx = 0.19f * boatScale;
    float cy = 0.575f * boatScale + yOffset;
    float r = 0.07f * boatScale;

    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= 100; i++) {
            float t = 2 * 3.1416 * i / 100;
            glVertex2f(cx + r * cos(t), cy + r * sin(t));
        }
    glEnd();
}


void display() {
    glClearColor(0.8f, 0.9f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    drawWater();


    float waveY = -0.45f + sin(10 * boatX + waveShift) * waveHeight;

    glPushMatrix();
    glTranslatef(boatX, 0.0f, 0.0f);
    drawBoat(waveY);
    drawFlag(waveY);
    glPopMatrix();

    glFlush();
}

void timer(int) {
    waveShift += waveSpeed;
    boatX += boatSpeed;

    if (boatX > 1.3f)
        boatX = -1.3f;

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(900, 700);
    glutCreateWindow("Moving Paper Boat with Flag on Wavy River");

    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}
