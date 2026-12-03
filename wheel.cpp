#include "wheel.h"
#include "gfx.h"
#include <cmath>
#include <algorithm>
#include <string>

namespace pp {
namespace wheel {

struct WheelData {
    RideMotion state;
    int level, dir;
    float angle, omega, targetAngle;
    bool reversePending;
    RideMotion pausedFrom;
};
static WheelData w;

// Default wheel pose, speed aur direction set karta hai.
void init() { reset(); }

// Reset exact initial angle par laata hai aur ride STOPPED karta hai.
void reset() {
    w.state=STOPPED; w.level=2; w.dir=1; w.angle=0;
    w.omega=0; w.targetAngle=0; w.reversePending=false; w.pausedFrom=STOPPED;
}

// Cabin aligned stop point 45-degree spacing par hota hai.
static float nextDockAngle() {
    float step=PI/4.0f;
    float target=(w.dir>0 ? (std::floor(w.angle/step)+1.0f)*step :
                              (std::ceil(w.angle/step)-1.0f)*step);
    float brakeDistance=(w.omega*w.omega)/(2.0f*0.65f)+0.02f;
    while (std::fabs(target-w.angle)<brakeDistance) target+=w.dir*step;
    return target;
}

// Ride keys common speed/state commands aur D reverse handle karte hain.
void key(unsigned char key) {
    if (key>='A' && key<='Z') key=static_cast<unsigned char>(key-'A'+'a');
    if (key=='r') { reset(); return; }
    if (key=='+' || key=='=') { if (w.level<5) ++w.level; return; }
    if (key=='-') { if (w.level>1) --w.level; return; }
    if (key=='p') {
        if (w.state==PAUSED) w.state=w.pausedFrom;
        else if (w.state==RUNNING || w.state==STOPPING) { w.pausedFrom=w.state; w.state=PAUSED; }
        return;
    }
    if (key=='s') {
        if (w.state==PAUSED) return;
        if (w.state==RUNNING) { w.targetAngle=nextDockAngle(); w.state=STOPPING; }
        else if (w.state==STOPPED) w.state=RUNNING;
        return;
    }
    if (key=='d') {
        if (w.state==PAUSED) return;
        if (w.state==RUNNING) { w.targetAngle=nextDockAngle(); w.reversePending=true; w.state=STOPPING; }
        else if (w.state==STOPPED) w.dir=-w.dir;
    }
}

// Accelerate/decelerate easing se wheel jerk ke bina move hota hai.
void update(float dt) {
    if (w.state==PAUSED || w.state==STOPPED) return;
    float base=0.28f+0.17f*w.level;
    if (w.state==RUNNING) {
        w.omega += (base-w.omega)*clampf(dt*2.0f,0.0f,1.0f);
        w.angle += w.dir*w.omega*dt;
        return;
    }
    float distance=std::fabs(w.targetAngle-w.angle);
    float desired=std::min(base,std::sqrt(2.0f*0.65f*distance));
    float change=clampf(desired-w.omega,-0.65f*dt,0.65f*dt);
    w.omega=std::max(0.0f,w.omega+change);
    if (distance < 0.012f || w.omega*dt >= distance) {
        w.angle=w.targetAngle; w.omega=0;
        if (w.reversePending) { w.dir=-w.dir; w.reversePending=false; w.state=RUNNING; }
        else w.state=STOPPED;
        return;
    }
    w.angle += w.dir*w.omega*dt;
}

// Cabin body riders ke saath upright draw hota hai, sirf orbit position rotate hoti hai.
static void drawCabin(float x, float y, float size, int index, bool night) {
    Color cabin[8]={color(RED,night),color(BLUE,night),color(GOLD,night),color(PURPLE,night),
                    color(GREEN,night),color(ORANGE,night),color(PINK,night),color(CYAN,night)};
    int s=static_cast<int>(size);
    gfx::setColor(color(OUTLINE,night)); gfx::fillRect(static_cast<int>(x)-s/2,static_cast<int>(y)-s/2,s+2,s+2);
    gfx::setColor(cabin[index%8]); gfx::fillRect(static_cast<int>(x)-s/2+1,static_cast<int>(y)-s/2+1,s,s-1);
    gfx::setColor(color(YELLOW,night)); gfx::fillRect(static_cast<int>(x)-2,static_cast<int>(y)+1,4,2);
    gfx::setColor(color(BROWN,night)); gfx::fillRect(static_cast<int>(x)-1,static_cast<int>(y)-2,2,3);
    gfx::setColor(color(WHITE,night)); gfx::putPixel(static_cast<int>(x)-1,static_cast<int>(y)+2);
}

// Wheel structure, transformed spokes, rim, hub aur cabins render karta hai.
void draw(bool night, float cx, float cy, float scale) {
    float r=35.0f*scale;
    int ri=static_cast<int>(r+0.5f);
    gfx::setColor(color(METAL,night));
    int supportW=std::max(2,static_cast<int>(6*scale));
    int supportH=std::max(4,static_cast<int>(18*scale));
    gfx::fillRect(static_cast<int>(cx-supportW/2),static_cast<int>(cy-r-18*scale),supportW,supportH);
    gfx::fillRect(static_cast<int>(cx-r*0.55f),static_cast<int>(cy-r-19*scale),std::max(4,static_cast<int>(r*1.1f)),std::max(2,static_cast<int>(3*scale)));
    gfx::setColor(color(OUTLINE,night)); gfx::circleMidpoint(static_cast<int>(cx),static_cast<int>(cy),ri+2);
    gfx::setColor(color(GOLD,night)); gfx::circleMidpoint(static_cast<int>(cx),static_cast<int>(cy),ri);
    transform::Mat3 spin=transform::pivotRotation(w.angle*180.0f/PI,cx,cy);
    for (int i=0; i<8; ++i) {
        float a=i*PI/4.0f;
        transform::Vec2 p0(cx,cy), p1(cx+r*std::cos(a),cy+r*std::sin(a));
        transform::Vec2 q0=transform::apply(spin,p0), q1=transform::apply(spin,p1);
        gfx::setColor(color(i%2 ? METAL : WHITE,night));
        gfx::lineBresenham(static_cast<int>(q0.x+0.5f),static_cast<int>(q0.y+0.5f),
                           static_cast<int>(q1.x+0.5f),static_cast<int>(q1.y+0.5f));
        float cabinAngle=a+w.angle;
        float bx=cx+(r+7*scale)*std::cos(cabinAngle);
        float by=cy+(r+7*scale)*std::sin(cabinAngle);
        drawCabin(bx,by,8.0f*scale,i,night);
        if (night) {
            gfx::setColor(color(i%2 ? CYAN : LIGHT,true));
            gfx::fillRect(static_cast<int>(q1.x)-1,static_cast<int>(q1.y)-1,3,3);
        }
    }
    gfx::setColor(color(RED,night)); gfx::fillCircle(static_cast<int>(cx),static_cast<int>(cy),static_cast<int>(5*scale));
    gfx::setColor(color(YELLOW,night)); gfx::fillCircle(static_cast<int>(cx),static_cast<int>(cy),static_cast<int>(2*scale+1));
    if (scale>=0.8f) {
        gfx::setColor(color(WHITE,night)); gfx::drawText(static_cast<int>(cx-22*scale),static_cast<int>(cy-r-29*scale),"MAGIC WHEEL");
    }
}

// Read-only ride status app HUD ko expose hota hai.
RideMotion motion() { return w.state; }
int speedLevel() { return w.level; }
int direction() { return w.dir; }

} // namespace wheel
} // namespace pp
