#include "train.h"
#include "gfx.h"
#include <algorithm>
#include <cmath>
#include <vector>

namespace pp {
namespace train {

struct TrackSample { transform::Vec2 p; float distance; };
struct TrainData {
    RideMotion state;
    int level, dir;
    float distance, speed, totalLength, stopDistance;
    bool reversePending;
    RideMotion pausedFrom;
    std::vector<TrackSample> table;
};
static TrainData t;
static transform::Vec2 anchors[4]={transform::Vec2(65,62),transform::Vec2(120,112),
    transform::Vec2(215,112),transform::Vec2(275,62)};
static transform::Vec2 tangents[4]={transform::Vec2(34,0),transform::Vec2(38,24),
    transform::Vec2(38,-20),transform::Vec2(30,-34)};

// C1 continuity ke liye adjacent cubic segments same endpoint tangent share karte hain.
static void segment(int index, transform::Vec2 &p0, transform::Vec2 &p1,
                    transform::Vec2 &p2, transform::Vec2 &p3) {
    int next=(index+1)%4;
    p0=anchors[index]; p3=anchors[next];
    p1=transform::Vec2(p0.x+tangents[index].x/3.0f,p0.y+tangents[index].y/3.0f);
    p2=transform::Vec2(p3.x-tangents[next].x/3.0f,p3.y-tangents[next].y/3.0f);
}

// Cubic point formula lookup table ke liye sample coordinate calculate karta hai.
static transform::Vec2 cubicPoint(const transform::Vec2 &a,const transform::Vec2 &b,
                                  const transform::Vec2 &c,const transform::Vec2 &d,float u) {
    float v=1-u;
    return transform::Vec2(v*v*v*a.x+3*v*v*u*b.x+3*v*u*u*c.x+u*u*u*d.x,
                           v*v*v*a.y+3*v*v*u*b.y+3*v*u*u*c.y+u*u*u*d.y);
}

// Arc-length LUT equal coach distance aur smooth path lookup enable karta hai.
static void buildTrack() {
    t.table.clear(); t.totalLength=0;
    transform::Vec2 last;
    for (int s=0; s<4; ++s) {
        transform::Vec2 a,b,c,d; segment(s,a,b,c,d);
        for (int i=(s==0 ? 0 : 1); i<=80; ++i) {
            transform::Vec2 p=cubicPoint(a,b,c,d,static_cast<float>(i)/80.0f);
            if (!t.table.empty()) {
                float dx=p.x-last.x, dy=p.y-last.y;
                t.totalLength += std::sqrt(dx*dx+dy*dy);
            }
            TrackSample sample; sample.p=p; sample.distance=t.totalLength;
            t.table.push_back(sample); last=p;
        }
    }
    if (t.table.size()>1) {
        float dx=t.table.front().p.x-t.table.back().p.x;
        float dy=t.table.front().p.y-t.table.back().p.y;
        t.totalLength += std::sqrt(dx*dx+dy*dy);
    }
}

// Distance ko wrap karke table se point aur local tangent interpolate hota hai.
static void positionAt(float distance, transform::Vec2 &p, transform::Vec2 &tangent) {
    if (t.table.size()<2) { p=transform::Vec2(65,62); tangent=transform::Vec2(1,0); return; }
    while (distance<0) distance+=t.totalLength;
    while (distance>=t.totalLength) distance-=t.totalLength;
    std::size_t i=1;
    while (i<t.table.size() && t.table[i].distance<distance) ++i;
    if (i>=t.table.size()) i=t.table.size()-1;
    const TrackSample &a=t.table[i-1], &b=t.table[i];
    float span=b.distance-a.distance;
    float f=span>0 ? (distance-a.distance)/span : 0;
    p=transform::Vec2(a.p.x+(b.p.x-a.p.x)*f,a.p.y+(b.p.y-a.p.y)*f);
    tangent=transform::Vec2(b.p.x-a.p.x,b.p.y-a.p.y);
    float len=std::sqrt(tangent.x*tangent.x+tangent.y*tangent.y);
    if (len>0.0001f) { tangent.x/=len; tangent.y/=len; }
}

// Reset LUT ko preserve karta hai, state aur train station par restore hote hain.
void reset() {
    t.state=STOPPED; t.level=2; t.dir=1; t.distance=0; t.speed=0;
    t.stopDistance=0; t.reversePending=false; t.pausedFrom=STOPPED;
    if (t.table.empty()) buildTrack();
}

// Train module startup mein pehle arc table build karta hai.
void init() { buildTrack(); reset(); }

// Station tak current direction mein forward arc distance return karta hai.
static float distanceToStation() {
    if (t.dir>0) return t.totalLength-t.distance;
    return t.distance;
}

// Key handling ride state, reverse, speed aur reset control karta hai.
void key(unsigned char key) {
    if (key>='A' && key<='Z') key=static_cast<unsigned char>(key-'A'+'a');
    if (key=='r') { reset(); return; }
    if (key=='+' || key=='=') { if (t.level<5) ++t.level; return; }
    if (key=='-') { if (t.level>1) --t.level; return; }
    if (key=='p') {
        if (t.state==PAUSED) t.state=t.pausedFrom;
        else if (t.state==RUNNING || t.state==STOPPING) { t.pausedFrom=t.state; t.state=PAUSED; }
        return;
    }
    if (key=='s') {
        if (t.state==PAUSED) return;
        if (t.state==RUNNING) {
            t.stopDistance=distanceToStation();
            float brake=(t.speed*t.speed)/(2.0f*24.0f)+0.5f;
            if (t.stopDistance<brake) t.stopDistance+=t.totalLength;
            t.state=STOPPING;
        } else if (t.state==STOPPED) t.state=RUNNING;
        return;
    }
    if (key=='d' && t.state!=PAUSED) {
        if (t.state==RUNNING) {
            t.stopDistance=distanceToStation();
            float brake=(t.speed*t.speed)/(2.0f*24.0f)+0.5f;
            if (t.stopDistance<brake) t.stopDistance+=t.totalLength;
            t.reversePending=true; t.state=STOPPING;
        }
        else if (t.state==STOPPED) t.dir=-t.dir;
    }
}

// Uphill/downhill tangent se speed factor banta hai, running speed positive rehti hai.
void update(float dt) {
    if (t.state==PAUSED || t.state==STOPPED) return;
    transform::Vec2 p,tan; positionAt(t.distance,p,tan);
    float base=13.0f+5.2f*t.level;
    float terrain=clampf(1.0f-tan.y*0.34f,0.70f,1.30f);
    float desired=base*terrain;
    if (t.state==STOPPING) {
        float remaining=t.stopDistance;
        desired=std::min(desired,std::sqrt(2.0f*24.0f*remaining));
        t.speed += clampf(desired-t.speed,-24.0f*dt,24.0f*dt);
        if (remaining<0.10f || t.speed*dt>=remaining) {
            t.distance=0.0f; t.stopDistance=0; t.speed=0;
            if (t.reversePending) { t.dir=-t.dir; t.reversePending=false; t.state=RUNNING; }
            else t.state=STOPPED;
            return;
        }
        float step=t.speed*dt;
        t.distance += t.dir*step; t.stopDistance-=step;
    } else {
        t.speed += (desired-t.speed)*clampf(dt*13.0f,0.0f,1.0f);
        if (t.speed<4.0f) t.speed=4.0f;
        t.distance += t.dir*t.speed*dt;
    }
    while (t.distance<0) t.distance+=t.totalLength;
    while (t.distance>=t.totalLength) t.distance-=t.totalLength;
}

// Canonical track coordinate ko requested ride centre aur scale par map karte hain.
static transform::Vec2 mapPoint(const transform::Vec2 &p,float cx,float cy,float scale) {
    transform::Mat3 map=transform::multiply(transform::translation(cx-170.0f*scale,cy-86.0f*scale),
                                             transform::scaling(scale,scale));
    return transform::apply(map,p);
}

// Local coach polygon ko matrix se transform karke scan-line rasterize karte hain.
static void drawVehicle(float x,float y,float angle,bool engine,bool night,float scale) {
    if (angle>PI/2 || angle<-PI/2) angle+=PI;
    transform::Vec2 local[4]={transform::Vec2(-9*scale,-4*scale),transform::Vec2(9*scale,-4*scale),
                              transform::Vec2(9*scale,4*scale),transform::Vec2(-9*scale,4*scale)};
    transform::Mat3 mat=transform::multiply(transform::translation(x,y),
                            transform::rotation(angle*180.0f/PI));
    transform::Vec2 world[4]; transform::applyToArray(mat,local,world,4);
    gfx::setColor(color(OUTLINE,night)); gfx::scanlineFill(world,4);
    gfx::setColor(color(engine ? RED : BLUE,night));
    transform::Vec2 inner[4]={transform::Vec2(-7*scale,-3*scale),transform::Vec2(7*scale,-3*scale),
                              transform::Vec2(7*scale,3*scale),transform::Vec2(-7*scale,3*scale)};
    transform::applyToArray(mat,inner,world,4); gfx::scanlineFill(world,4);
    gfx::setColor(color(YELLOW,night));
    transform::Vec2 roof[4]={transform::Vec2(-5*scale,4*scale),transform::Vec2(5*scale,4*scale),
                             transform::Vec2(5*scale,6*scale),transform::Vec2(-5*scale,6*scale)};
    transform::applyToArray(mat,roof,world,4); gfx::scanlineFill(world,4);
    gfx::setColor(color(METAL,night));
    for (int k=-1; k<=1; k+=2) {
        transform::Vec2 wheel=transform::apply(mat,transform::Vec2(k*5*scale,-5*scale));
        gfx::fillCircle(static_cast<int>(wheel.x),static_cast<int>(wheel.y),static_cast<int>(2*scale+1));
    }
}

// Track, supports, station aur four connected train cars ek frame mein draw hote hain.
void draw(bool night,float cx,float cy,float scale) {
    gfx::setColor(color(METAL,night));
    for (int x=82; x<=260; x+=28) gfx::lineBresenham(static_cast<int>(cx+(x-170)*scale),
        static_cast<int>(cy+(49-86)*scale),static_cast<int>(cx+(x-170)*scale),
        static_cast<int>(cy+(70-86)*scale));
    for (int s=0; s<4; ++s) {
        transform::Vec2 a,b,c,d; segment(s,a,b,c,d);
        transform::Vec2 prev=mapPoint(a,cx,cy,scale);
        for (int i=1; i<=48; ++i) {
            transform::Vec2 p=cubicPoint(a,b,c,d,static_cast<float>(i)/48.0f);
            p=mapPoint(p,cx,cy,scale);
            gfx::setColor(color(OUTLINE,night));
            gfx::lineBresenham(static_cast<int>(prev.x+0.5f),static_cast<int>(prev.y+0.5f),
                               static_cast<int>(p.x+0.5f),static_cast<int>(p.y+0.5f));
            gfx::setColor(color(WHITE,night));
            gfx::lineBresenham(static_cast<int>(prev.x+0.5f),static_cast<int>(prev.y+0.5f)+2,
                               static_cast<int>(p.x+0.5f),static_cast<int>(p.y+0.5f)+2);
            prev=p;
        }
        transform::Vec2 ma=mapPoint(a,cx,cy,scale), mb=mapPoint(b,cx,cy,scale);
        transform::Vec2 mc=mapPoint(c,cx,cy,scale), md=mapPoint(d,cx,cy,scale);
        gfx::setColor(color(METAL,night));
        gfx::bezier(ma,mb,mc,md,48);
    }
    gfx::setColor(color(ORANGE,night)); gfx::fillRect(static_cast<int>(cx-105*scale),
        static_cast<int>(cy-28*scale),std::max(3,static_cast<int>(25*scale)),std::max(2,static_cast<int>(8*scale)));
    if (scale>=0.8f) {
        gfx::setColor(color(WHITE,night)); gfx::drawText(static_cast<int>(cx-103*scale),
            static_cast<int>(cy-25*scale),"STATION");
    }
    for (int i=3; i>=0; --i) {
        transform::Vec2 p,tan;
        positionAt(t.distance-t.dir*static_cast<float>(i)*17.0f,p,tan);
        if (t.dir<0) { tan.x=-tan.x; tan.y=-tan.y; }
        float a=std::atan2(tan.y,tan.x);
        transform::Vec2 q=mapPoint(p,cx,cy,scale);
        drawVehicle(q.x,q.y,a,i==0,night,scale);
    }
    if (scale>=0.8f) {
        gfx::setColor(color(WHITE,night)); gfx::drawText(static_cast<int>(cx-31*scale),
            static_cast<int>(cy-57*scale),"CRAZY TRAIN");
    }
}

// Ride status HUD getters.
RideMotion motion() { return t.state; }
int speedLevel() { return t.level; }
int direction() { return t.dir; }

} // namespace train
} // namespace pp
