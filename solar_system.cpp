// ===============================================
//  Solar System Simulation  (Beginner Level)
//  Language : C++   Library : GLUT   IDE : Code::Blocks
// ===============================================
#include <GL/glut.h>
#include <math.h>

#define PI 3.14159265f

// ---------- DATA FOR 8 PLANETS ----------
// Order: Mercury, Venus, Earth, Mars, Jupiter, Saturn, Uranus, Neptune
float orbitRadius[8] = { 1.5, 2.2, 3.0, 3.8, 5.0, 6.3, 7.4, 8.4 };   // distance from Sun
float planetSize[8]  = { 0.12, 0.20, 0.22, 0.15, 0.50, 0.42, 0.30, 0.28 };
float planetSpeed[8] = { 4.0, 3.0, 2.0, 1.6, 0.9, 0.6, 0.4, 0.3 };   // how fast it moves
float planetColor[8][3] = {
    {0.6, 0.6, 0.6},   // Mercury - grey
    {0.9, 0.7, 0.3},   // Venus   - orange
    {0.2, 0.4, 1.0},   // Earth   - blue
    {0.9, 0.3, 0.1},   // Mars    - red
    {0.8, 0.6, 0.4},   // Jupiter - brown
    {0.9, 0.8, 0.5},   // Saturn  - gold
    {0.5, 0.8, 0.9},   // Uranus  - light blue
    {0.2, 0.2, 0.8}    // Neptune - dark blue
};

float planetAngle[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };   // current angle of each planet
float moonAngle = 0;                                  // angle of Earth's Moon

// ---------- DRAW ONE ORBIT CIRCLE ----------
void drawOrbit(float radius)
{
    glColor3f(0.3, 0.3, 0.3);          // dark grey line
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 100; i++)
    {
        float a = 2 * PI * i / 100;
        glVertex3f(radius * cos(a), 0, radius * sin(a));
    }
    glEnd();
}

// ---------- DRAW EVERYTHING ----------
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Camera: placed above and in front, looking at the Sun (0,0,0)
    gluLookAt(0, 9, 14,    0, 0, 0,    0, 1, 0);

    // ----- SUN -----
    glColor3f(1.0, 0.9, 0.0);          // yellow
    glutSolidSphere(0.9, 30, 30);

    // ----- PLANETS -----
    for (int i = 0; i < 8; i++)
    {
        drawOrbit(orbitRadius[i]);

        glPushMatrix();                              // save position
            glRotatef(planetAngle[i], 0, 1, 0);      // rotate around the Sun
            glTranslatef(orbitRadius[i], 0, 0);      // move away from the Sun
            glColor3f(planetColor[i][0], planetColor[i][1], planetColor[i][2]);
            glutSolidSphere(planetSize[i], 20, 20);

            // Moon only for Earth (i = 2)
            if (i == 2)
            {
                glRotatef(moonAngle, 0, 1, 0);
                glTranslatef(0.5, 0, 0);
                glColor3f(0.8, 0.8, 0.8);
                glutSolidSphere(0.07, 10, 10);
            }
        glPopMatrix();                               // go back to Sun position
    }

    glutSwapBuffers();
}

// ---------- ANIMATION (runs again and again) ----------
void update(int value)
{
    for (int i = 0; i < 8; i++)
    {
        planetAngle[i] += planetSpeed[i];            // move planet a little
        if (planetAngle[i] > 360) planetAngle[i] -= 360;
    }
    moonAngle += 8;

    glutPostRedisplay();                             // ask to redraw
    glutTimerFunc(30, update, 0);                    // call again after 30 ms
}

// ---------- WINDOW RESIZE ----------
void reshape(int w, int h)
{
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45, (float)w / h, 1, 100);
    glMatrixMode(GL_MODELVIEW);
}

// ---------- MAIN ----------
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Solar System Simulation");

    glClearColor(0, 0, 0.05, 1);       // dark space background
    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(30, update, 0);

    glutMainLoop();
    return 0;
}
