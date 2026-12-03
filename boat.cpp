#include "boat.h"
#include "gfx.h"
#include <cmath>

namespace pp {
namespace boat {

struct BoatData { RideMotion state, pausedFrom; int level; float phase, amplitude, theta, omega; };
static BoatData b;

// Boat ke initial phase aur default speed level ko set karte hain.
void reset() {
    b.state=STOPPED; b.pausedFrom=STOPPED; b.level=2; b.phase=0; b.amplitude=0; b.theta=0; b.omega=0;
}

// Module startup par pendulum reset pose se start hota hai.
void init() { reset(); }

// Start/stop amplitude easing aur pause/resume ko key se control karte hain.
void key(unsigned char key) {
    if (key>='A' && key<='Z') key=static_cast<unsigned char>(key-'A'+'a');
    if (key=='r') { reset(); return; }
    if (key=='+' || key=='=') { if (b.level<5) ++b.level; return; }
    if (key=='-') { if (b.level>1) --b.level; return; }
    if (key=='p') {
        if (b.state==PAUSED) b.state=b.pausedFrom;
        else if (b.state==RUNNING || b.state==STOPPING) { b.pausedFrom=b.state; b.state=PAUSED; }
        return;
    }
    if (key=='s' && b.state!=PAUSED) {
        if (b.state==RUNNING) b.state=STOPPING;
        else if (b.state==STOPPED) b.state=RUNNING;
    }
}

// Theta = amplitude*sin(phase); amplitude smoothly build ya decay hota hai.
void update(float dt) {
    if (b.state==PAUSED || b.state==STOPPED) return;
    float maxAmp=0.30f+0.105f*b.level;
    if (b.state==RUNNING) {
        b.amplitude += (maxAmp-b.amplitude)*clampf(dt*0.55f,0.0f,1.0f);
        b.omega=1.0f+0.22f*b.level;
    } else {
        b.amplitude += (0.0f-b.amplitude)*clampf(dt*1.05f,0.0f,1.0f);
        b.omega=0.8f+0.12f*b.level;
        if (b.amplitude<0.006f) {
            b.amplitude=0; b.theta=0; b.state=STOPPED; return;
        }
    }
    b.phase += b.omega*dt;
    b.theta=b.amplitude*std::sin(b.phase);
}

// Swing arm, A-frame aur boat vertices matrices se transform kiye jaate hain.
void draw(bool night,float cx,float cy,float scale) {
    float pivotX=cx, pivotY=cy+22*scale;
    gfx::setColor(color(OUTLINE,night));
    gfx::lineBresenham(static_cast<int>(cx-27*scale),static_cast<int>(cy-29*scale),
                       static_cast<int>(cx),static_cast<int>(cy+30*scale));
    gfx::lineBresenham(static_cast<int>(cx+27*scale),static_cast<int>(cy-29*scale),
                       static_cast<int>(cx),static_cast<int>(cy+30*scale));
    gfx::setColor(color(METAL,night));
    gfx::lineBresenham(static_cast<int>(cx-27*scale),static_cast<int>(cy-29*scale),
                       static_cast<int>(cx+27*scale),static_cast<int>(cy-29*scale));
    gfx::fillRect(static_cast<int>(cx-32*scale),static_cast<int>(cy-32*scale),
                  static_cast<int>(64*scale),static_cast<int>(4*scale));
    transform::Mat3 swing=transform::pivotRotation(b.theta*180.0f/PI,pivotX,pivotY);
    transform::Vec2 left=transform::apply(swing,transform::Vec2(cx-24*scale,pivotY-41*scale));
    transform::Vec2 right=transform::apply(swing,transform::Vec2(cx+24*scale,pivotY-41*scale));
    gfx::setColor(color(GOLD,night));
    gfx::lineBresenham(static_cast<int>(pivotX),static_cast<int>(pivotY),static_cast<int>(left.x),static_cast<int>(left.y));
    gfx::lineBresenham(static_cast<int>(pivotX),static_cast<int>(pivotY),static_cast<int>(right.x),static_cast<int>(right.y));
    transform::Vec2 local[5]={transform::Vec2(-24*scale,-42*scale),
        transform::Vec2(-18*scale,-52*scale),transform::Vec2(18*scale,-52*scale),
        transform::Vec2(24*scale,-42*scale),transform::Vec2(0,-39*scale)};
    transform::Vec2 world[5];
    transform::Mat3 translateTo=transform::translation(pivotX,pivotY);
    transform::Mat3 rotate=transform::rotation(b.theta*180.0f/PI);
    transform::Mat3 around=transform::multiply(translateTo,transform::multiply(rotate,
                                  transform::translation(-pivotX,-pivotY)));
    transform::applyToArray(around,local,world,5);
    gfx::setColor(color(OUTLINE,night)); gfx::scanlineFill(world,5);
    gfx::setColor(color(RED,night));
    transform::Vec2 inner[5]={transform::Vec2(-21*scale,-43*scale),
        transform::Vec2(-16*scale,-50*scale),transform::Vec2(16*scale,-50*scale),
        transform::Vec2(21*scale,-43*scale),transform::Vec2(0,-41*scale)};
    transform::applyToArray(around,inner,world,5); gfx::scanlineFill(world,5);
    gfx::setColor(color(YELLOW,night));
    for (int i=-1; i<=1; ++i) {
        transform::Vec2 rider=transform::apply(around,transform::Vec2(cx+i*12*scale,pivotY-43*scale));
        gfx::fillRect(static_cast<int>(rider.x-2*scale),static_cast<int>(rider.y),
                      static_cast<int>(4*scale),static_cast<int>(5*scale));
        gfx::setColor(color(BROWN,night)); gfx::fillRect(static_cast<int>(rider.x-1),
                      static_cast<int>(rider.y+5*scale),static_cast<int>(2*scale+1),static_cast<int>(3*scale));
        gfx::setColor(color(YELLOW,night));
    }
    if (scale>=0.8f) {
        gfx::setColor(color(WHITE,night));
        gfx::drawText(static_cast<int>(cx-32*scale),static_cast<int>(cy-68*scale),"SWINGING BOAT");
    }
}

// App ride HUD ke liye state aur speed getters.
RideMotion motion() { return b.state; }
int speedLevel() { return b.level; }

} // namespace boat
} // namespace pp
