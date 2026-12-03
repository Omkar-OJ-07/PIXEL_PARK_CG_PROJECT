#ifndef PIXEL_PARK_WHEEL_H
#define PIXEL_PARK_WHEEL_H
// Magic Wheel ride ka public interface.

#include "config.h"

namespace pp {
namespace wheel {
void init();
void reset();
void update(float dt);
void draw(bool night, float cx, float cy, float scale);
void key(unsigned char key);
RideMotion motion();
int speedLevel();
int direction();
} // namespace wheel
} // namespace pp
#endif
