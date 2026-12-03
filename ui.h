#ifndef PIXEL_PARK_UI_H
#define PIXEL_PARK_UI_H
// Reusable menu, HUD aur panel drawing helpers.

#include "config.h"
#include <string>

namespace pp {
namespace ui {
void panel(int x, int y, int w, int h, bool night);
void header(const std::string &title, const std::string &hint, bool night);
void label(int x, int y, const std::string &text, bool night, bool accent = false);
void shadowText(int x, int y, const std::string &text, bool night, bool accent = false);
void bar(int x, int y, int width, int height, float value, Color fill, bool night);
void footer(const std::string &text, bool night);
} // namespace ui
} // namespace pp
#endif
