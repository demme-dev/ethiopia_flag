#include <GL/glut.h>
#include <cmath>
#include <string>
#include <vector>

// ─── Constants ────────────────────────────────────────────────
const float PI = 3.14159265358979f;
const int   WIN_W = 900;
const int   WIN_H = 600;

// Flag stripe heights
const float STRIPE_H = WIN_H / 3.0f;   // 200px each stripe

// Center emblem (on yellow stripe center)
const float CX = WIN_W / 2.0f;         // 450
const float CY = STRIPE_H + STRIPE_H / 2.0f;  // 300

// Emblem: SVG uses r=120 local units. We use CIRCLE_R=100, so scale = 100/120
const float CIRCLE_R = 100.0f;
const float SVG_SCALE = CIRCLE_R / 120.0f;  // ~0.8333

// Wave animation
const float WAVE_AMPLITUDE  = 20.0f;
const float WAVE_FREQUENCY  = 3.0f;
const int   FLAG_SEGMENTS   = 250;
float waveTime = 0.0f;

// ─── Wave deformation (shared by flag and emblem) ─────────────
float getWaveDeformation(float x) {
    float u = x / WIN_W;
    return sin(waveTime + u * PI * WAVE_FREQUENCY) * WAVE_AMPLITUDE;
}

// ─── Draw filled circle ───────────────────────────────────────
void drawFilledCircle(float cx, float cy, float r, int segments = 100) {
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= segments; i++) {
            float angle = 2.0f * PI * i / segments;
            glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
        }
    glEnd();
}

// ─── Draw a pentagram line star ───────────────────────────────
void drawPentagram(float cx, float cy, float radius) {
    float pts[5][2];
    for (int i = 0; i < 5; i++) {
        float angle = -PI / 2.0f + i * 2.0f * PI / 5.0f;
        pts[i][0] = cx + radius * cos(angle);
        pts[i][1] = cy + radius * sin(angle);
    }

    glLineWidth(10.0f);
    glBegin(GL_LINE_LOOP);
        int index = 0;
        for (int i = 0; i < 5; i++) {
            glVertex2f(pts[index][0], pts[index][1]);
            index = (index + 2) % 5;
        }
    glEnd();
    glLineWidth(1.0f);
}

void drawStarRays(float cx, float cy, float circleR) {
    float rayInnerR = circleR * 0.28f;
    float rayOuterR = circleR * 0.84f;

    glLineWidth(8.0f);
    glBegin(GL_LINES);
        for (int i = 0; i < 5; i++) {
            float angle = -PI / 2.0f + PI / 5.0f + i * 2.0f * PI / 5.0f;
            float ix = cx + rayInnerR * cos(angle);
            float iy = cy + rayInnerR * sin(angle);
            float ox = cx + rayOuterR * cos(angle);
            float oy = cy + rayOuterR * sin(angle);
            glVertex2f(ix, iy);
            glVertex2f(ox, oy);
        }
    glEnd();
    glLineWidth(1.0f);
}

// ─── Draw Ethiopian emblem (accurate to official SVG) ─────────
void drawEthiopianEmblem() {
    float wave = getWaveDeformation(CX);
    float cy   = CY + wave;

    // Blue circle  (#0f47af)
    glColor3f(0.059f, 0.278f, 0.686f);
    drawFilledCircle(CX, cy, CIRCLE_R, 120);

    // Yellow pentagram and rays
    glColor3f(0.988f, 0.867f, 0.035f);  // #fcdd09
    drawStarRays(CX, cy, CIRCLE_R);
    drawPentagram(CX, cy, CIRCLE_R * 0.46f);
}

// ─── Draw wavy flag stripes ────────────────────────────────────
void drawFlagWave() {
    int seg = FLAG_SEGMENTS;

    // GREEN stripe
    glColor3f(0.0f, 0.537f, 0.188f);  // #078930
    glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= seg; i++) {
            float x = (WIN_W / (float)seg) * i;
            float w = getWaveDeformation(x);
            glVertex2f(x, 0 + w);
            glVertex2f(x, STRIPE_H + w);
        }
    glEnd();

    // YELLOW stripe
    glColor3f(0.988f, 0.867f, 0.035f);  // #fcdd09
    glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= seg; i++) {
            float x = (WIN_W / (float)seg) * i;
            float w = getWaveDeformation(x);
            glVertex2f(x, STRIPE_H + w);
            glVertex2f(x, STRIPE_H * 2 + w);
        }
    glEnd();

    // RED stripe
    glColor3f(0.855f, 0.071f, 0.102f);  // #da121a
    glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= seg; i++) {
            float x = (WIN_W / (float)seg) * i;
            float w = getWaveDeformation(x);
            glVertex2f(x, STRIPE_H * 2 + w);
            glVertex2f(x, WIN_H + w);
        }
    glEnd();
}

// ─── Display callback ─────────────────────────────────────────
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawFlagWave();
    drawEthiopianEmblem();

    // Title
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(WIN_W / 2.0f - 130, 22);
    const char* title = "Ethiopian National Flag";
    for (const char* c = title; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);

    glutSwapBuffers();
}

// ─── Reshape ──────────────────────────────────────────────────
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WIN_W, WIN_H, 0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ─── Timer ────────────────────────────────────────────────────
void timer(int value) {
    waveTime += 0.05f;
    if (waveTime >= 2.0f * PI) waveTime -= 2.0f * PI;
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void idle() {
    glutPostRedisplay();
}

// ─── Main ─────────────────────────────────────────────────────
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIN_W, WIN_H);
    glutInitWindowPosition(200, 100);
    glutCreateWindow("Ethiopian National Flag");

    glClearColor(0.15f, 0.15f, 0.15f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);
    glutTimerFunc(16, timer, 0);
    reshape(WIN_W, WIN_H);

    glutMainLoop();
    return 0;
}