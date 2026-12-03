#ifndef PIXEL_PARK_TRAIN_H
#define PIXEL_PARK_TRAIN_H
// Crazy Train ride aur arc-length track ka public interface.

#include "config.h"

namespace pp {
namespace train {
void init();
void reset();
void update(float dt);
void draw(bool night, float cx, float cy, float scale);
void key(unsigned char key);
RideMotion motion();
int speedLevel();
int direction();
} // namespace train
} // namespace pp
#endif
