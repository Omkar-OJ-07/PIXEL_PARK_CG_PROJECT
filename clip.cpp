#include "clip.h"
#include "gfx.h"
#include <cmath>

namespace pp {
namespace clipping {

// Outcode bit se point window ke kis side hai yeh pata chalta hai.
static int outCode(const transform::Vec2 &p, const RectClip &r) {
    int code=0;
    if (p.x < r.left) code|=1;
    else if (p.x > r.right) code|=2;
    if (p.y < r.bottom) code|=4;
    else if (p.y > r.top) code|=8;
    return code;
}

// Cohen-Sutherland line ko accept, reject ya intersection par trim karta hai.
bool cohenSutherland(transform::Vec2 &a, transform::Vec2 &b, const RectClip &r) {
    int ca=outCode(a,r), cb=outCode(b,r);
    for (int guard=0; guard<12; ++guard) {
        if ((ca|cb)==0) return true;
        if ((ca&cb)!=0) return false;
        int outside=ca ? ca : cb;
        float x=0, y=0, dx=b.x-a.x, dy=b.y-a.y;
        if (outside&8) { if (std::fabs(dy)<0.00001f) return false; y=r.top; x=a.x+dx*(r.top-a.y)/dy; }
        else if (outside&4) { if (std::fabs(dy)<0.00001f) return false; y=r.bottom; x=a.x+dx*(r.bottom-a.y)/dy; }
        else if (outside&2) { if (std::fabs(dx)<0.00001f) return false; x=r.right; y=a.y+dy*(r.right-a.x)/dx; }
        else { if (std::fabs(dx)<0.00001f) return false; x=r.left; y=a.y+dy*(r.left-a.x)/dx; }
        if (outside==ca) { a=transform::Vec2(x,y); ca=outCode(a,r); }
        else { b=transform::Vec2(x,y); cb=outCode(b,r); }
    }
    return false;
}

// Boundary intersection helper Sutherland-Hodgman polygon clipping mein use hota hai.
static transform::Vec2 intersectEdge(const transform::Vec2 &a, const transform::Vec2 &b,
                                     int edge, const RectClip &r) {
    float t=0;
    if (edge==0 || edge==1) {
        float x=(edge==0 ? r.left : r.right);
        t=(x-a.x)/(b.x-a.x);
        return transform::Vec2(x,a.y+t*(b.y-a.y));
    }
    float y=(edge==2 ? r.bottom : r.top);
    t=(y-a.y)/(b.y-a.y);
    return transform::Vec2(a.x+t*(b.x-a.x),y);
}

// Har clip boundary par inside/outside transitions ke intersection add hote hain.
std::vector<transform::Vec2> sutherlandHodgman(
    const std::vector<transform::Vec2> &polygon, const RectClip &r) {
    std::vector<transform::Vec2> output=polygon;
    for (int edge=0; edge<4 && !output.empty(); ++edge) {
        std::vector<transform::Vec2> input=output;
        output.clear();
        for (std::size_t i=0; i<input.size(); ++i) {
            transform::Vec2 current=input[i], previous=input[(i+input.size()-1)%input.size()];
            bool cin=(edge==0 ? current.x>=r.left : edge==1 ? current.x<=r.right :
                     edge==2 ? current.y>=r.bottom : current.y<=r.top);
            bool pin=(edge==0 ? previous.x>=r.left : edge==1 ? previous.x<=r.right :
                     edge==2 ? previous.y>=r.bottom : previous.y<=r.top);
            if (cin) {
                if (!pin) output.push_back(intersectEdge(previous,current,edge,r));
                output.push_back(current);
            } else if (pin) output.push_back(intersectEdge(previous,current,edge,r));
        }
    }
    return output;
}

// C demo mein original rejected portions dim aur clipped results bright dikhte hain.
void drawDemo(bool night) {
    RectClip r={88,38,232,142};
    gfx::setColor(color(WHITE,night));
    gfx::drawText(92,166,"DIM=ORIGINAL  BRIGHT=CLIPPED");
    gfx::setColor(color(CYAN,night));
    gfx::outlineRect(static_cast<int>(r.left),static_cast<int>(r.bottom),
                     static_cast<int>(r.right-r.left),static_cast<int>(r.top-r.bottom));
    transform::Vec2 lines[4][2]={
        {transform::Vec2(45,55),transform::Vec2(270,130)},
        {transform::Vec2(110,20),transform::Vec2(205,165)},
        {transform::Vec2(100,90),transform::Vec2(215,90)},
        {transform::Vec2(30,150),transform::Vec2(60,160)}
    };
    gfx::setColor(Color(0.36f,0.40f,0.48f));
    for (int i=0; i<4; ++i)
        gfx::lineBresenham(static_cast<int>(lines[i][0].x),static_cast<int>(lines[i][0].y),
                           static_cast<int>(lines[i][1].x),static_cast<int>(lines[i][1].y));
    gfx::setColor(color(GOLD,night));
    for (int i=0; i<4; ++i) {
        transform::Vec2 a=lines[i][0], b=lines[i][1];
        if (cohenSutherland(a,b,r))
            gfx::lineBresenham(static_cast<int>(a.x+0.5f),static_cast<int>(a.y+0.5f),
                               static_cast<int>(b.x+0.5f),static_cast<int>(b.y+0.5f));
    }
    std::vector<transform::Vec2> poly;
    poly.push_back(transform::Vec2(65,62)); poly.push_back(transform::Vec2(165,155));
    poly.push_back(transform::Vec2(260,75)); poly.push_back(transform::Vec2(170,20));
    gfx::setColor(Color(0.32f,0.34f,0.40f));
    gfx::outlinePolygon(&poly[0],static_cast<int>(poly.size()));
    std::vector<transform::Vec2> clipped=sutherlandHodgman(poly,r);
    if (clipped.size()>=3) {
        gfx::setColor(color(ORANGE,night));
        gfx::scanlineFill(&clipped[0],static_cast<int>(clipped.size()));
        gfx::setColor(color(YELLOW,night));
        gfx::outlinePolygon(&clipped[0],static_cast<int>(clipped.size()));
    }
    gfx::setColor(color(WHITE,night));
    gfx::drawText(92,26,"COHEN LINE + S-H POLYGON");
}

} // namespace clipping
} // namespace pp
