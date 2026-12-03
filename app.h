#ifndef PIXEL_PARK_APP_H
#define PIXEL_PARK_APP_H
// App callbacks aur screen controller ka public interface.

namespace pp {
namespace app {
void init();
void display();
void reshape(int width, int height);
void keyboard(unsigned char key, int x, int y);
void special(int key, int x, int y);
void timer(int value);
} // namespace app
} // namespace pp
#endif
