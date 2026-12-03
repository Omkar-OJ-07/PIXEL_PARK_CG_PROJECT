#ifndef PIXEL_PARK_CLIP_H
#define PIXEL_PARK_CLIP_H
// Line aur polygon clipping algorithms ka public interface.

#include "config.h"
#include "transform.h"
#include <vector>

namespace pp {
namespace clipping {

struct RectClip { float left, bottom, right, top; };
bool cohenSutherland(transform::Vec2 &a, transform::Vec2 &b, const RectClip &window);
std::vector<transform::Vec2> sutherlandHodgman(
    const std::vector<transform::Vec2> &polygon, const RectClip &window);
void drawDemo(bool night);

} // namespace clipping
} // namespace pp
#endif
