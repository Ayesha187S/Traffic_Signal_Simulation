#include <windows.h>
#include <GL/glut.h>
#include <string>
#include <cmath>
using namespace std;

const int WIDTH = 900;
const int HEIGHT = 600;

// Traffic signal
enum Signal {
    RED,
    YELLOW,
    GREEN
};

Signal currentSignal = RED;

// Car position
float carX = -140.0f;

// Cloud positions
float cloud1X = 150;
float cloud2X = 450;
float cloud3X = 750;

// Rain drops
const int RAIN_COUNT = 100;
float rainX[RAIN_COUNT];
float rainY[RAIN_COUNT];

// Controls
bool paused = false;
bool isDay = true;
bool rainOn = true;

// Timer
int dayNightTimer = 0;

// Draw rectangle
void drawRect(float x1, float y1, float x2, float y2,
              float r, float g, float b) {

    glColor3f(r, g, b);

    glBegin(GL_QUADS);

    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);

    glEnd();
}

// Draw circle
void drawCircle(float x, float y, float radius,
                float r, float g, float b) {

    glColor3f(r, g, b);

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(x, y);

    for (int i = 0; i <= 100; i++) {

        float angle = 2.0f * 3.14159f * i / 100;

        glVertex2f(
            x + radius * cos(angle),
            y + radius * sin(angle)
        );
    }

    glEnd();
}

// Draw text
void drawText(float x, float y, string text) {

    glColor3f(1, 1, 1);

    glRasterPos2f(x, y);

    for (char c : text) {
        glutBitmapCharacter(
            GLUT_BITMAP_HELVETICA_18, c
        );
    }
}

// Draw clouds
void drawCloud(float x, float y) {

    float r, g, b;

    if (isDay) {
        r = 0.75f;
        g = 0.78f;
        b = 0.82f;
    }
    else {
        r = 0.38f;
        g = 0.42f;
        b = 0.48f;
    }

    drawCircle(x, y, 22, r, g, b);
    drawCircle(x + 25, y + 12, 28, r, g, b);
    drawCircle(x + 52, y, 22, r, g, b);
}

// Draw sky and sun or moon
void drawSky() {

    if (isDay) {

        // Day sky
        drawRect(0, 350, 900, 600,
                 0.40f, 0.75f, 0.96f);

        // Sun
        drawCircle(820, 520, 40,
                   1.0f, 0.85f, 0.0f);
    }

    else {

        // Night sky
        drawRect(0, 350, 900, 600,
                 0.04f, 0.06f, 0.20f);

        // Moon
        drawCircle(820, 520, 35,
                   0.95f, 0.95f, 0.75f);

        // Stars
        for (int i = 0; i < 25; i++) {

            float x = (i * 137 + 50) % 880;
            float y = 370 + (i * 73) % 200;

            drawCircle(x, y, 2,
                       1, 1, 1);
        }
    }

    // Moving clouds
    drawCloud(cloud1X, 510);
    drawCloud(cloud2X, 550);
    drawCloud(cloud3X, 480);
}

// Draw rain
void drawRain() {

    if (!rainOn)
        return;

    glColor3f(0.75f, 0.85f, 1.0f);

    glBegin(GL_LINES);

    for (int i = 0; i < RAIN_COUNT; i++) {

        glVertex2f(rainX[i], rainY[i]);

        glVertex2f(
            rainX[i] - 5,
            rainY[i] - 15
        );
    }

    glEnd();
}

// Draw road
void drawRoad() {

    // Grass
    if (isDay) {
        drawRect(0, 0, 900, 350,
                 0.25f, 0.65f, 0.22f);
    }
    else {
        drawRect(0, 0, 900, 350,
                 0.07f, 0.20f, 0.10f);
    }

    // Road
    drawRect(0, 150, 900, 350,
             0.22f, 0.22f, 0.24f);

    // Road borders
    drawRect(0, 145, 900, 150,
             1, 1, 1);

    drawRect(0, 350, 900, 355,
             1, 1, 1);

    // Road markings
    for (int i = 20; i < 900; i += 140) {

        drawRect(i, 247, i + 75, 253,
                 1, 1, 1);
    }

    // Stop line
    drawRect(610, 150, 618, 350,
             1, 1, 1);

    // Trees
    for (int i = 70; i <= 520; i += 150) {

        drawRect(i + 20, 365, i + 40, 415,
                 0.40f, 0.22f, 0.10f);

        if (isDay) {
            drawCircle(i + 30, 430, 32,
                       0.05f, 0.48f, 0.15f);
        }
        else {
            drawCircle(i + 30, 430, 32,
                       0.03f, 0.20f, 0.08f);
        }
    }
}

// Draw traffic light
void drawTrafficLight() {

    // Pole
    drawRect(700, 350, 712, 500,
             0.30f, 0.30f, 0.30f);

    // Signal body
    drawRect(670, 400, 742, 540,
             0.05f, 0.05f, 0.05f);

    // Red
    if (currentSignal == RED) {
        drawCircle(706, 510, 18, 1, 0, 0);
    }
    else {
        drawCircle(706, 510, 18,
                   0.30f, 0.02f, 0.02f);
    }

    // Yellow
    if (currentSignal == YELLOW) {
        drawCircle(706, 470, 18,
                   1, 0.85f, 0);
    }
    else {
        drawCircle(706, 470, 18,
                   0.30f, 0.25f, 0);
    }

    // Green
    if (currentSignal == GREEN) {
        drawCircle(706, 430, 18,
                   0, 1, 0);
    }
    else {
        drawCircle(706, 430, 18,
                   0.02f, 0.30f, 0.02f);
    }

    // Status
    if (currentSignal == RED)
        drawText(750, 510, "RED - STOP");

    else if (currentSignal == YELLOW)
        drawText(750, 470, "YELLOW - WAIT");

    else
        drawText(750, 430, "GREEN - GO");
}

// Draw car
void drawCar() {

    // Car body
    drawRect(carX, 210, carX + 115, 250,
             0.05f, 0.25f, 0.90f);

    // Upper body
    drawRect(carX + 25, 250,
             carX + 90, 280,
             0.05f, 0.25f, 0.90f);

    // Windows
    drawRect(carX + 32, 255,
             carX + 57, 273,
             0.65f, 0.90f, 1);

    drawRect(carX + 62, 255,
             carX + 83, 273,
             0.65f, 0.90f, 1);

    // Wheels
    drawCircle(carX + 25, 210, 13, 0, 0, 0);
    drawCircle(carX + 90, 210, 13, 0, 0, 0);

    // Wheel centers
    drawCircle(carX + 25, 210, 5,
               0.7f, 0.7f, 0.7f);

    drawCircle(carX + 90, 210, 5,
               0.7f, 0.7f, 0.7f);

    // Headlight
    drawCircle(carX + 110, 235, 6,
               1, 1, 0.4f);
}

// Display everything
void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    drawRoad();
    drawRain();
    drawTrafficLight();
    drawCar();

    // Project title
    drawText(20, 570,
             "TRAFFIC SIGNAL SIMULATION");

    // Weather status
    if (isDay)
        drawText(20, 535, "DAY MODE");
    else
        drawText(20, 535, "NIGHT MODE");

    if (rainOn)
        drawText(20, 505, "RAIN: ON");
    else
        drawText(20, 505, "RAIN: OFF");

    if (paused)
        drawText(350, 570, "PAUSED");

    // Keyboard instructions
    drawText(20, 110, "1 = RED");
    drawText(20, 85, "2 = YELLOW");
    drawText(20, 60, "3 = GREEN");
    drawText(20, 35, "0 = RESTART");

    drawText(400, 110, "D = DAY / NIGHT");
    drawText(400, 85, "T = RAIN ON / OFF");
    drawText(400, 60, "SPACE = PAUSE / RESUME");

    glutSwapBuffers();
}

// Update animation
void update(int value) {

    if (!paused) {

        // Car movement
        // Car stops at the signal when it is red or yellow.
        // Once it passes the stop line, it can finish crossing.
        if (currentSignal == GREEN || carX >= 495) {
            carX += 2.0f;
        }

        // Reset car position
        if (carX > 950) {
            carX = -140;
        }

        // Move clouds
        cloud1X += 0.5f;
        cloud2X += 0.4f;
        cloud3X += 0.6f;

        // Cloud reset
        if (cloud1X > 950)
            cloud1X = -100;

        if (cloud2X > 950)
            cloud2X = -100;

        if (cloud3X > 950)
            cloud3X = -100;

        // Rain movement
        if (rainOn) {

            for (int i = 0; i < RAIN_COUNT; i++) {

                rainY[i] -= 8.0f;

                if (rainY[i] < 0) {

                    rainY[i] = 600;
                    rainX[i] = (i * 83 + 30) % 900;
                }
            }
        }


    }

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

// Keyboard controls
void keyboard(unsigned char key, int x, int y) {

    // Traffic signal controls
    if (key == '1') {
        currentSignal = RED;
    }

    else if (key == '2') {
        currentSignal = YELLOW;
    }

    else if (key == '3') {
        currentSignal = GREEN;
    }

    // Restart
    else if (key == '0') {

        currentSignal = RED;
        carX = -140;

        paused = false;
        isDay = true;
        rainOn = true;

        dayNightTimer = 0;
    }

    // Pause / Resume
    else if (key == ' ') {
        paused = !paused;
    }

    // Day / Night
    else if (key == 'd' || key == 'D') {

        isDay = !isDay;
        dayNightTimer = 0;
    }

    // Rain On / Off
    else if (key == 't' || key == 'T') {

        rainOn = !rainOn;
    }

    glutPostRedisplay();
}

// Initialize
void init() {

    glClearColor(0, 0, 0, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, WIDTH, 0, HEIGHT);

    glMatrixMode(GL_MODELVIEW);

    // Initialize rain positions
    for (int i = 0; i < RAIN_COUNT; i++) {

        rainX[i] = (i * 83 + 30) % 900;
        rainY[i] = (i * 47 + 20) % 600;
    }
}

// Main function
int main(int argc, char** argv) {

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(WIDTH, HEIGHT);

    glutInitWindowPosition(100, 50);

    glutCreateWindow("Traffic Signal Simulation");

    init();

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
