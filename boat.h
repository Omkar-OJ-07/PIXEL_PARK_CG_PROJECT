#ifndef PIXEL_PARK_BOAT_H
#define PIXEL_PARK_BOAT_H
// Swinging Boat ride ka public interface.

#include "config.h"

namespace pp {
namespace boat {
void init();
void reset();
void update(float dt);
void draw(bool night, float cx, float cy, float scale);
void key(unsigned char key);
RideMotion motion();
int speedLevel();
} // namespace boat
} // namespace pp
#endif
