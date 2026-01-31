#include <GL/glut.h>
#include <cmath>

// Draw Circle Function
void drawCircle(float cx, float cy, float r) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);

    for (int i = 0; i <= 100; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / 100.0f;
        float x = r * cos(theta);
        float y = r * sin(theta);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // OVAL CAT FACE
    glPushMatrix();
    glScalef(1.25f, 1.0f, 1.0f);
    glColor3f(0.95f, 0.95f, 1.0f);
    drawCircle(0.0f, 0.0f, 0.50f);
    glPopMatrix();

    // EARS
    glColor3f(0.95f, 0.95f, 1.0f);
    glBegin(GL_TRIANGLES);
    // LEFT OUTER EAR
    glVertex2f(-0.62f, 0.10f);
    glVertex2f(-0.50f, 0.82f);
    glVertex2f(-0.12f, 0.40f);
    // RIGHT OUTER EAR
    glVertex2f(0.62f, 0.10f);
    glVertex2f(0.50f, 0.82f);
    glVertex2f(0.12f, 0.40f);
    glEnd();

    // Inner ear
    glColor3f(0.60f, 0.40f, 0.80f);
    glBegin(GL_TRIANGLES);
    // Left ear
    glVertex2f(-0.54f, 0.20f);
    glVertex2f(-0.45f, 0.70f);
    glVertex2f(-0.19f, 0.44f);
    // Right ear
    glVertex2f(0.54f, 0.20f);
    glVertex2f(0.45f, 0.70f);
    glVertex2f(0.19f, 0.44f);
    glEnd();

    // Eyes
    glColor3f(0.1f, 0.1f, 0.1f);
    drawCircle(-0.22f, 0.05f, 0.11f);
    drawCircle(0.22f, 0.05f, 0.11f);

    glColor3f(1, 1, 1);
    drawCircle(-0.22f, 0.05f, 0.015f);
    drawCircle(0.22f, 0.05f, 0.015f);

    drawCircle(-0.18f, 0.10f, 0.04f);
    drawCircle(0.18f, 0.10f, 0.04f);

    // Pink ovals under eyes (adjusted)
    glColor3f(0.75f, 0.45f, 0.75f);

    // Left pink oval
    glPushMatrix();
    glTranslatef(-0.34f, -0.13f, 0.0f); // slightly lower
    glScalef(1.0f, 0.6f, 1.0f);          // make it oval
    drawCircle(0.0f, 0.0f, 0.13f);
    glPopMatrix();

    // Right pink oval
    glPushMatrix();
    glTranslatef(0.34f, -0.13f, 0.0f);  // slightly lower
    glScalef(1.0f, 0.6f, 1.0f);          // make it oval
    drawCircle(0.0f, 0.0f, 0.13f);
    glPopMatrix();

    // Triangle nose
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.0f, -0.099f);
    glVertex2f(-0.045f, -0.065f);
    glVertex2f(0.045f, -0.065f);
    glEnd();

    // Small pink nose detail
    glColor3f(1.0f, 0.4f, 0.7f);
    drawCircle(0.035f, -0.072f, 0.012f);

    // MOUTH
    glLineWidth(4);
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.10f, -0.07f);
    glVertex2f(0.0f, -0.13f);
    glVertex2f(0.10f, -0.07f);
    glEnd();

    // Face lines
    glLineWidth(5);
    glBegin(GL_LINES);
    // Left
    glVertex2f(-0.62f, 0.03f); glVertex2f(-0.45f, 0.03f);
    glVertex2f(-0.62f, -0.05f); glVertex2f(-0.46f, -0.05f);
    // Right
    glVertex2f(0.62f, 0.03f); glVertex2f(0.45f, 0.03f);
    glVertex2f(0.62f, -0.05f); glVertex2f(0.46f, -0.05f);
    // Forehead
    glVertex2f(-0.08f, 0.50f); glVertex2f(-0.08f, 0.35f);
    glVertex2f(0.00f, 0.50f);  glVertex2f(0.00f, 0.35f);
    glVertex2f(0.08f, 0.50f);  glVertex2f(0.08f, 0.35f);
    glEnd();

    glFlush();
}

void init() {
    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(-1, 1, -1, 1);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Oval Cat Face With Triangle Nose and Pink Oval Under Eyes");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
