#ifndef PIXEL_PARK_BALLOON_H
#define PIXEL_PARK_BALLOON_H
// Balloon Pop mini-game ka public interface.

#include "config.h"

namespace pp {
namespace balloon {
void init();
void reset();
void leave();
void update(float dt);
void draw(bool night);
void key(unsigned char key);
void specialKey(int key);
int score();
int best();
float timeLeft();
GameState state();
} // namespace balloon
} // namespace pp
#endif
