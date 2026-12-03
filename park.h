#ifndef PIXEL_PARK_PARK_H
#define PIXEL_PARK_PARK_H
// Shared amusement-park scenery ka public interface.

#include "config.h"

namespace pp {
namespace park {
void init();
void reset();
void update(float dt, bool animationEnabled);
void draw(bool night, float sceneClock);
} // namespace park
} // namespace pp
#endif
