#ifndef PIXEL_PARK_GFX_H
#define PIXEL_PARK_GFX_H
// Pixel raster, fill aur curve primitives ka public interface.

#include "config.h"
#include "transform.h"
#include <string>
#include <vector>

namespace pp {
namespace gfx {

void init(int width, int height);
void reshape(int width, int height);
void beginFrame(Color clearColor);
void setColor(Color c);
void putPixel(int x, int y);
void fillRect(int x, int y, int width, int height);
void outlineRect(int x, int y, int width, int height);
void lineDDA(int x1, int y1, int x2, int y2);
void lineBresenham(int x1, int y1, int x2, int y2);
void circleMidpoint(int cx, int cy, int radius);
void fillCircle(int cx, int cy, int radius);
void scanlineFill(const transform::Vec2 *points, int count);
void outlinePolygon(const transform::Vec2 *points, int count, bool useDDA = false);
void bezier(const transform::Vec2 &p0, const transform::Vec2 &p1,
            const transform::Vec2 &p2, const transform::Vec2 &p3, int steps = 48);
void drawText(int x, int y, const std::string &text, void *font = 0);
void floodFillSpriteDemo(int x, int y, int scale);

} // namespace gfx
} // namespace pp
#endif
