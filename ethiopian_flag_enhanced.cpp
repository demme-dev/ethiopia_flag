#include <GL/freeglut.h>
#include <cmath>
#include <string>

const float PI = 3.14159265358979f;
const int WIN_W = 900;
const int WIN_H = 600;

const float STRIPE_H = WIN_H / 3.0f;
const float CX = WIN_W / 2.0f;
const float CY = WIN_H / 2.0f;

// From SVG: circle r=120, scaled by 1.6667, in 1200x600 canvas
// => pixel radius = 120 * 1.6667 = 200px in 1200-wide SVG
// Scale to our 900-wide window: 200 * (900/1200) = 150px
const float CIRCLE_R = 150.0f * 0.65f; // ~97px, visually good proportion

const float WAVE_AMPLITUDE = 10.0f;
const float WAVE_FREQUENCY = 3.5f;
const int FLAG_SEGMENTS = 260;
float waveTime = 0.0f;

float getWaveDeformation(float x) {
    float u = x / WIN_W;
    return sinf(waveTime + u * PI * WAVE_FREQUENCY) * WAVE_AMPLITUDE;
}

void drawWaveStripe(float y0, float y1, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= FLAG_SEGMENTS; i++) {
            float x = (WIN_W / (float)FLAG_SEGMENTS) * i;
            float w = getWaveDeformation(x);
            glVertex2f(x, y0 + w);
            glVertex2f(x, y1 + w);
        }
    glEnd();
}

// ─── Draw filled rectangle ─────────────────────────────────────
void drawRect(float x, float y, float w, float h) {
    glBegin(GL_QUADS);
        glVertex2f(x,     y);
        glVertex2f(x + w, y);
        glVertex2f(x + w, y + h);
        glVertex2f(x,     y + h);
    glEnd();
}

// ─── Draw filled circle ────────────────────────────────────────
void drawFilledCircle(float cx, float cy, float r, int seg = 120) {
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= seg; i++) {
            float a = 2.0f * PI * i / seg;
            glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
        }
    glEnd();
}

void rotatePoint(float px, float py, float angle, float &rx, float &ry) {
    float c = cosf(angle);
    float s = sinf(angle);
    rx = px * c - py * s;
    ry = px * s + py * c;
}

void drawRegularStar(float cx, float cy, float outerR, float innerR, float rotationDeg) {
    glBegin(GL_POLYGON);
        for (int i = 0; i < 10; i++) {
            float angle = (rotationDeg + 90.0f + i * 36.0f) * PI / 180.0f;
            float radius = (i % 2 == 0) ? outerR : innerR;
            glVertex2f(cx + radius * cosf(angle), cy + radius * sinf(angle));
        }
    glEnd();
}

void drawStarRays(float cx, float cy, float circleR) {
    float rayInnerR = circleR * 0.42f;
    float rayOuterR = circleR * 0.92f;
    float halfWidth = 3.2f * PI / 180.0f;

    glBegin(GL_TRIANGLES);
        for (int i = 0; i < 5; i++) {
            float centerAngle = (90.0f + 36.0f + i * 72.0f) * PI / 180.0f;
            float leftAngle = centerAngle - halfWidth;
            float rightAngle = centerAngle + halfWidth;

            glVertex2f(cx + rayInnerR * cosf(leftAngle), cy + rayInnerR * sinf(leftAngle));
            glVertex2f(cx + rayOuterR * cosf(centerAngle), cy + rayOuterR * sinf(centerAngle));
            glVertex2f(cx + rayInnerR * cosf(rightAngle), cy + rayInnerR * sinf(rightAngle));
        }
    glEnd();
}

// ─── Draw Ethiopian star emblem ────────────────────────────────
void drawEmblem(float cx, float cy, float circleR) {
    float outerR = circleR * 0.46f;
    float innerR = outerR * 0.382f; // regular 5-point star ratio
    glColor3f(0.988f, 0.867f, 0.035f);  // #fcdd09 yellow

    drawRegularStar(cx, cy, outerR, innerR, 0.0f);
    drawStarRays(cx, cy, circleR);
}

// ─── Draw bitmap text ──────────────────────────────────────────
void drawText(float x, float y, const std::string& text, void* font = GLUT_BITMAP_HELVETICA_18) {
    glRasterPos2f(x, y);
    for (char c : text)
        glutBitmapCharacter(font, c);
}

// ─── Display callback ──────────────────────────────────────────
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Wavy flag stripes
    drawWaveStripe(STRIPE_H * 2, WIN_H, 0.027f, 0.537f, 0.188f); // green
    drawWaveStripe(STRIPE_H, STRIPE_H * 2, 0.988f, 0.867f, 0.035f); // yellow
    drawWaveStripe(0, STRIPE_H, 0.855f, 0.071f, 0.102f); // red

    float emblemWave = getWaveDeformation(CX) * 0.45f;
    float emblemY = CY + emblemWave;

    // Blue circle center
    glColor3f(0.059f, 0.278f, 0.686f);   // #0f47af
    drawFilledCircle(CX, emblemY, CIRCLE_R);

    // Star + rays
    drawEmblem(CX, emblemY, CIRCLE_R);

    // Label text (top center)
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(WIN_W / 2.0f - 115.0f, WIN_H - 22.0f, "Ethiopian National Flag");

    glFlush();
}

// ─── Reshape callback ──────────────────────────────────────────
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WIN_W, 0, WIN_H);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void timer(int value) {
    waveTime += 0.05f;
    if (waveTime >= 2.0f * PI) waveTime -= 2.0f * PI;
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

// ─── Main ──────────────────────────────────────────────────────
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WIN_W, WIN_H);
    glutInitWindowPosition(150, 100);
    glutCreateWindow("Ethiopian National Flag");

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(16, timer, 0);
    glutMainLoop();
    return 0;
}
