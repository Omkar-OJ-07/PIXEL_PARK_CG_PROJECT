#ifndef PIXEL_PARK_MAGNET_H
#define PIXEL_PARK_MAGNET_H
// Magnet Catch mini-game ka public interface.

#include "config.h"

namespace pp {
namespace magnet {
void init();
void reset();
void leave();
void update(float dt);
void draw(bool night);
void key(unsigned char key);
void specialKey(int key);
int score();
int best();
int lives();
float energy();
float timeLeft();
GameState state();
} // namespace magnet
} // namespace pp
#endif
