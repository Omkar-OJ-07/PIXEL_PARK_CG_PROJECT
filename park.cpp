#include "park.h"
#include "gfx.h"
#include <cmath>

namespace pp {
namespace park {

static float visitorX[4];
static float birdX[3];
static float fountainT=0.0f;

// Park visitor aur bird ki starting positions reset karte hain.
void init() {
    visitorX[0]=28; visitorX[1]=58; visitorX[2]=260; visitorX[3]=292;
    birdX[0]=42; birdX[1]=110; birdX[2]=218; fountainT=0;
}

// Scenery reset par saare moving actors initial spot par aate hain.
void reset() { init(); }

// Delta-time se visitors aur birds smoothly move karte hain.
void update(float dt, bool animationEnabled) {
    if (!animationEnabled) return;
    fountainT += dt;
    for (int i=0; i<4; ++i) {
        visitorX[i] += (i%2==0 ? 12.0f : -10.0f)*dt;
        if (visitorX[i] > 315) visitorX[i]=-8;
        if (visitorX[i] < -9) visitorX[i]=316;
    }
    for (int i=0; i<3; ++i) {
        birdX[i] += (18.0f+i*4.0f)*dt;
        if (birdX[i] > 330) birdX[i]=-12;
    }
}

// Ek cloud 3-4 pixel blocks se banta hai, smooth circle use nahi hota.
static void drawCloud(int x, int y, bool night) {
    gfx::setColor(color(CLOUD,night));
    gfx::fillRect(x,y,20,6); gfx::fillRect(x+4,y+5,12,5);
    gfx::fillRect(x-3,y+2,7,5); gfx::fillRect(x+16,y+2,7,5);
}

// Tree trunk aur square foliage pixel-art tree banate hain.
static void drawTree(int x, int y, bool night) {
    gfx::setColor(color(BROWN,night)); gfx::fillRect(x+6,y,5,15);
    gfx::setColor(color(GREEN,night));
    gfx::fillRect(x+1,y+12,15,10); gfx::fillRect(x+4,y+20,9,6);
    gfx::setColor(color(GRASS_DARK,night)); gfx::fillRect(x+3,y+11,3,2);
}

// Visitor ek simple body, head aur legs se represent hota hai.
static void drawVisitor(float x, int y, bool night, int shirt) {
    Color tops[4]={color(RED,night),color(BLUE,night),color(PURPLE,night),color(ORANGE,night)};
    gfx::setColor(color(OUTLINE,night)); gfx::fillRect(static_cast<int>(x)+1,y+8,6,10);
    gfx::setColor(color(YELLOW,night)); gfx::fillRect(static_cast<int>(x)+2,y+17,5,5);
    gfx::setColor(tops[shirt%4]); gfx::fillRect(static_cast<int>(x),y+8,8,8);
    gfx::setColor(color(BROWN,night)); gfx::fillRect(static_cast<int>(x)+1,y,2,8);
    gfx::fillRect(static_cast<int>(x)+5,y,2,8);
}

// Ticket booth park entrance ke paas fixed service point hai.
static void drawTicketBooth(bool night) {
    gfx::setColor(color(OUTLINE,night)); gfx::fillRect(12,31,34,25);
    gfx::setColor(color(ORANGE,night)); gfx::fillRect(14,33,30,21);
    gfx::setColor(color(RED,night)); gfx::fillRect(11,54,36,5);
    gfx::setColor(color(WHITE,night)); gfx::drawText(23,44,"TIX");
    gfx::setColor(color(BROWN,night)); gfx::fillRect(25,33,8,9);
    gfx::setColor(color(YELLOW,night)); gfx::fillRect(26,37,6,5);
}

// Food stall ke canopy aur counter ko rectangles se draw karte hain.
static void drawStall(int x, bool night, const char *name) {
    gfx::setColor(color(OUTLINE,night)); gfx::fillRect(x,31,30,20);
    gfx::setColor(color(WHITE,night)); gfx::fillRect(x+2,33,26,14);
    gfx::setColor(color(RED,night)); gfx::fillRect(x,47,30,5);
    gfx::setColor(color(YELLOW,night)); gfx::fillRect(x+2,53,26,4);
    gfx::setColor(color(OUTLINE,night)); gfx::drawText(x+3,37,name);
}

// Lamppost night mode mein yellow light dikhata hai.
static void drawLamp(int x, bool night) {
    gfx::setColor(color(METAL,night)); gfx::fillRect(x,27,2,26);
    gfx::fillRect(x-3,52,8,3);
    gfx::setColor(color(night ? LIGHT : YELLOW,night)); gfx::fillRect(x-2,55,6,5);
    if (night) { gfx::setColor(Color(0.45f,0.40f,0.15f)); gfx::fillRect(x-5,60,12,2); }
}

// Fountain water jets time ke saath height badalte hain.
static void drawFountain(bool night) {
    gfx::setColor(color(OUTLINE,night)); gfx::fillRect(142,24,38,5);
    gfx::setColor(color(METAL,night)); gfx::fillRect(146,27,30,3);
    gfx::setColor(color(WATER,night));
    int h=5+static_cast<int>(3.0f*(0.5f+0.5f*std::sin(fountainT*4.0f)));
    gfx::fillRect(154,30,3,h); gfx::fillRect(165,30,3,h+2);
    gfx::fillRect(150,30,2,4); gfx::fillRect(171,30,2,4);
}

// Indian flag ka tricolour staff ke top par show hota hai.
static void drawFlag(int x, bool night) {
    gfx::setColor(color(METAL,night)); gfx::fillRect(x,50,2,28);
    gfx::setColor(color(FLAG_SAFFRON,night)); gfx::fillRect(x+2,72,13,4);
    gfx::setColor(color(FLAG_WHITE,night)); gfx::fillRect(x+2,68,13,4);
    gfx::setColor(color(FLAG_GREEN,night)); gfx::fillRect(x+2,64,13,4);
    gfx::setColor(color(BLUE,night)); gfx::putPixel(x+8,70);
}

// Bird ke do wings DDA line se draw hote hain.
static void drawBird(int x, int y, bool night) {
    gfx::setColor(color(OUTLINE,night));
    gfx::lineDDA(x,y,x+4,y+3); gfx::lineDDA(x+4,y+3,x+8,y);
}

// Park ka sky, celestial body, clouds aur distant hills render hote hain.
static void drawSkyAndHills(bool night, float sceneClock) {
    gfx::setColor(color(SKY,night)); gfx::fillRect(0,60,320,103);
    if (night) {
        gfx::setColor(color(WHITE,night));
        for (int i=0; i<28; ++i) {
            int x=(i*47+13)%320, y=82+(i*31)%76;
            if ((i%3)==0) gfx::fillRect(x,y,2,2); else gfx::putPixel(x,y);
        }
        gfx::setColor(color(LIGHT,night)); gfx::fillCircle(275,137,10);
        gfx::setColor(color(SKY,night)); gfx::fillCircle(280,141,9);
    } else {
        gfx::setColor(color(YELLOW,night)); gfx::fillCircle(275,137,11);
    }
    drawCloud(static_cast<int>(20+std::fmod(sceneClock*3,340))-20,125,night);
    drawCloud(static_cast<int>(170+std::fmod(sceneClock*2,180))-10,145,night);
    transform::Vec2 hill1[5]={transform::Vec2(0,70),transform::Vec2(45,97),
        transform::Vec2(92,69),transform::Vec2(140,96),transform::Vec2(185,69)};
    gfx::setColor(color(HILL,night)); gfx::scanlineFill(hill1,5);
    transform::Vec2 hill2[4]={transform::Vec2(130,65),transform::Vec2(205,102),
        transform::Vec2(265,67),transform::Vec2(320,92)};
    gfx::setColor(color(HILL_DARK,night)); gfx::scanlineFill(hill2,4);
}

// Main park environment ek consistent 320x180 coordinate system use karta hai.
void draw(bool night, float sceneClock) {
    drawSkyAndHills(night,sceneClock);
    gfx::setColor(color(GRASS,night)); gfx::fillRect(0,18,320,53);
    gfx::setColor(color(GRASS_DARK,night)); gfx::fillRect(0,18,320,4);
    gfx::setColor(color(PATH,night)); gfx::fillRect(0,20,320,11);
    gfx::setColor(color(PATH_DARK,night)); gfx::fillRect(0,20,320,2);
    drawTree(56,55,night); drawTree(245,58,night); drawTree(302,54,night);
    gfx::setColor(color(OUTLINE,night));
    for (int x=0; x<320; x+=12) { gfx::fillRect(x,14,2,11); gfx::fillRect(x+2,22,8,2); }
    drawTicketBooth(night); drawStall(68,night,"EAT"); drawStall(212,night,"DRK");
    drawLamp(105,night); drawLamp(198,night); drawFountain(night); drawFlag(286,night);
    gfx::setColor(color(OUTLINE,night));
    gfx::fillRect(116,91,5,35); gfx::fillRect(199,91,5,35);
    gfx::fillRect(116,123,88,5);
    gfx::setColor(color(ORANGE,night)); gfx::fillRect(120,124,80,5);
    gfx::setColor(color(WHITE,night)); gfx::drawText(120,125,"PIXEL PARK");
    gfx::setColor(color(RED,night)); gfx::fillRect(114,128,92,3);
    for (int i=0; i<4; ++i) drawVisitor(visitorX[i],21,night,i);
    for (int i=0; i<3; ++i) drawBird(static_cast<int>(birdX[i]),112+(i%2)*16,night);
}

} // namespace park
} // namespace pp
