#include <GL/freeglut.h>
#include <string>

float angle = 0.0f;
float scaleVal = 1.0f;
bool growing = true;

float tx = 0.0f;
bool movingRight = true;

bool enableRotate = true;
bool enableScale  = true;
bool enableMove   = true;

int winW = 800, winH = 600;

struct Rect { int x, y, w, h; };
Rect cbRotate    = {20,  winH - 50, 18, 18};
Rect cbScale     = {20,  winH - 80, 18, 18};
Rect cbMove      = {20,  winH - 110, 18, 18};
Rect btnReset    = {20,  winH - 150, 100, 26};

bool inRect(const Rect& r, int px, int py) {
    return px >= r.x && px <= r.x + r.w && py >= r.y && py <= r.y + r.h;
}

void drawString(int x, int y, const char* s) {
    glRasterPos2i(x, y);
    for (const char* p = s; *p; ++p) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *p);
}

void drawCheckbox(const Rect& r, bool checked, const char* label) {
    glBegin(GL_LINE_LOOP);
    glVertex2i(r.x, r.y);
    glVertex2i(r.x + r.w, r.y);
    glVertex2i(r.x + r.w, r.y + r.h);
    glVertex2i(r.x, r.y + r.h);
    glEnd();
    if (checked) {
        glBegin(GL_LINES);
        glVertex2i(r.x + 3, r.y + r.h/2);
        glVertex2i(r.x + r.w - 3, r.y + r.h/2);
        glEnd();
    }
    drawString(r.x + r.w + 8, r.y + r.h - 3, label);
}

void drawButton(const Rect& r, const char* label) {
    glBegin(GL_LINE_LOOP);
    glVertex2i(r.x, r.y);
    glVertex2i(r.x + r.w, r.y);
    glVertex2i(r.x + r.w, r.y + r.h);
    glVertex2i(r.x, r.y + r.h);
    glEnd();
    drawString(r.x + 8, r.y + r.h - 8, label);
}

void init() {
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    GLfloat lightPos[] = {1.0f, 1.0f, 1.0f, 0.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    GLfloat ambient[] = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat diffuse[] = {0.8f, 0.8f, 0.8f, 1.0f};
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
}

void drawCubeScene() {
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(5,4,5, 0,0,0, 0,1,0);

    if (enableMove)      glTranslatef(tx, 0.0f, 0.0f);
    if (enableRotate)    glRotatef(angle, 1.0f, 1.0f, 0.0f);
    if (enableScale)     glScalef(scaleVal, scaleVal, scaleVal);

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);          
    glLineWidth(1.5f);
    glColor3f(1.0f, 1.0f, 1.0f);     
    glutWireCube(0.9f);                
    glPopAttrib();

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_POLYGON_BIT);
    glEnable(GL_LIGHTING);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);             

    glColor4f(0.2f, 0.6f, 0.9f, 0.45f);

    glutSolidCube(1.5f);
    glPopAttrib();
}

void drawOverlay() {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, winW, 0, winH);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    glColor3f(1,1,1);
    drawCheckbox(cbRotate, enableRotate, "Rotate");
    drawCheckbox(cbScale,  enableScale,  "Scale");
    drawCheckbox(cbMove,   enableMove,   "Translate");
    drawButton(btnReset, "Reset");
    drawString(20, winH - 20, "Click to toggle. Any combination works.");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    drawCubeScene();
    drawOverlay();
    glutSwapBuffers();
}

void timer(int) {
    if (enableRotate) {
        angle += 2.0f;
        if (angle > 360) angle -= 360;
    }
    if (enableScale) {
        if (growing) {
            scaleVal += 0.01f;
            if (scaleVal > 1.5f) growing = false;
        } else {
            scaleVal -= 0.01f;
            if (scaleVal < 0.5f) growing = true;
        }
    }
    if (enableMove) {
        if (movingRight) {
            tx += 0.02f;
            if (tx > 2.0f) movingRight = false;
        } else {
            tx -= 0.02f;
            if (tx < -2.0f) movingRight = true;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // ~60 fps
}

void reshape(int w, int h) {
    winW = w; winH = (h == 0) ? 1 : h;
    glViewport(0, 0, winW, winH);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (float)winW/winH, 1.0, 20.0);

    cbRotate = {20, winH - 50, 18, 18};
    cbScale  = {20, winH - 80, 18, 18};
    cbMove   = {20, winH - 110, 18, 18};
    btnReset = {20, winH - 150, 100, 26};
}

void mouse(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;
    int yy = winH - y; 

    if (inRect(cbRotate, x, yy)) enableRotate = !enableRotate;
    else if (inRect(cbScale, x, yy)) enableScale = !enableScale;
    else if (inRect(cbMove, x, yy)) enableMove = !enableMove;
    else if (inRect(btnReset, x, yy)) {
        angle = 0.0f;
        scaleVal = 1.0f;
        growing = true;
        tx = 0.0f;
        movingRight = true;
        enableRotate = enableScale = enableMove = true;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("FreeGLUT Cube - Hollow Inner Cube");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}
