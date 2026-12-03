#include "ui.h"
#include "gfx.h"

namespace pp {
namespace ui {

// Panel ke dark outer border se menu aur HUD readable rehte hain.
void panel(int x, int y, int w, int h, bool night) {
    // Dark fill in both modes: all panel text is WHITE/GOLD, so a cream day fill made it invisible.
    gfx::setColor(color(OUTLINE,night)); gfx::fillRect(x,y,w,h);
    gfx::setColor(color(GOLD,night)); gfx::fillRect(x+1,y+1,w-2,h-2);
    gfx::setColor(night ? Color(0.05f,0.08f,0.16f) : Color(0.09f,0.14f,0.28f));
    gfx::fillRect(x+2,y+2,w-4,h-4);
}

// Text with a 1px dark drop shadow, readable over sky, grass and path.
void shadowText(int x, int y, const std::string &text, bool night, bool accent) {
    gfx::setColor(color(OUTLINE,night)); gfx::drawText(x+1,y-1,text);
    gfx::setColor(color(accent ? GOLD : WHITE,night)); gfx::drawText(x,y,text);
}

// Har screen par common title strip aur key hint show hota hai.
void header(const std::string &title, const std::string &hint, bool night) {
    gfx::setColor(color(OUTLINE,night)); gfx::fillRect(0,163,CANVAS_W,17);
    gfx::setColor(color(GOLD,night)); gfx::drawText(7,168,title);
    gfx::setColor(color(WHITE,night)); gfx::drawText(120,168,hint);
}

// Accent label important state aur score ko highlight karta hai.
void label(int x, int y, const std::string &text, bool night, bool accent) {
    gfx::setColor(color(accent ? GOLD : WHITE,night));
    gfx::drawText(x,y,text);
}

// HUD bar value ko 0..1 clamp karke proportional rectangle draw karta hai.
void bar(int x, int y, int width, int height, float value, Color fill, bool night) {
    gfx::setColor(color(OUTLINE,night)); gfx::fillRect(x,y,width,height);
    int inner=static_cast<int>((width-2)*clampf(value,0.0f,1.0f));
    gfx::setColor(fill); gfx::fillRect(x+1,y+1,inner,height-2);
}

// Footer controls ko fixed bottom row par rakhta hai.
void footer(const std::string &text, bool night) {
    gfx::setColor(color(OUTLINE,night)); gfx::fillRect(0,0,CANVAS_W,12);
    gfx::setColor(color(WHITE,night)); gfx::drawText(5,3,text);
}

} // namespace ui
} // namespace pp
