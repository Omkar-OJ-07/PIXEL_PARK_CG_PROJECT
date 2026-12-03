#include <cstdlib>
#include <GL/glut.h>
#include "gfx.h"
#include "app.h"

// GLUT entry point; callbacks app module se connect hote hain.
int main(int argc,char **argv) {
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1280,720);
    glutInitWindowPosition(80,40);
    glutCreateWindow("PIXEL PARK - Interactive Pixelated Amusement Park");
    pp::app::init();
    pp::gfx::init(1280,720);
    glutDisplayFunc(pp::app::display);
    glutReshapeFunc(pp::app::reshape);
    glutKeyboardFunc(pp::app::keyboard);
    glutSpecialFunc(pp::app::special);
    glutTimerFunc(16,pp::app::timer,0);
    glutMainLoop();
    return 0;
}
