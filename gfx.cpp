#include <cstdlib>
#include <GL/glut.h>
#include "gfx.h"
#include <algorithm>
#include <cmath>

namespace pp {
namespace gfx {

// Logical viewport ko window ke andar centre karke letterbox banate hain.
void reshape(int width, int height) {
    if (width < 1) width = 1;
    if (height < 1) height = 1;
    float target = static_cast<float>(CANVAS_W) / CANVAS_H;
    float actual = static_cast<float>(width) / height;
    int vw = width, vh = height, vx = 0, vy = 0;
    if (actual > target) {
        vw = static_cast<int>(height * target);
        vx = (width - vw) / 2;
    } else {
        vh = static_cast<int>(width / target);
        vy = (height - vh) / 2;
    }
    glViewport(vx, vy, vw, vh);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, CANVAS_W, 0, CANVAS_H);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// OpenGL ko flat pixel-art mode mein initialise karte hain.
void init(int width, int height) {
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glDisable(GL_LINE_SMOOTH);
    glDisable(GL_POLYGON_SMOOTH);
    glDisable(GL_POINT_SMOOTH);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    reshape(width, height);
}

// Har frame clear hota hai; double buffer baad mein swap hota hai.
void beginFrame(Color clearColor) {
    glClearColor(clearColor.r, clearColor.g, clearColor.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
}

// Shared RGB setter sab raster primitives use karte hain.
void setColor(Color c) { glColor3f(c.r, c.g, c.b); }

// Ek logical pixel 1x1 square hai, point-size par depend nahi karta.
void putPixel(int x, int y) {
    glBegin(GL_QUADS);
    glVertex2i(x, y); glVertex2i(x+1, y);
    glVertex2i(x+1, y+1); glVertex2i(x, y+1);
    glEnd();
}

// Filled rectangle single quad se banta hai, pixel rows mein loop nahi.
void fillRect(int x, int y, int width, int height) {
    if (width <= 0 || height <= 0) return;
    glBegin(GL_QUADS);
    glVertex2i(x,y); glVertex2i(x+width,y);
    glVertex2i(x+width,y+height); glVertex2i(x,y+height);
    glEnd();
}

// Rectangle outline integer raster lines se draw hota hai.
void outlineRect(int x, int y, int width, int height) {
    lineBresenham(x,y,x+width,y);
    lineBresenham(x+width,y,x+width,y+height);
    lineBresenham(x+width,y+height,x,y+height);
    lineBresenham(x,y+height,x,y);
}

// DDA arbitrary octants mein max(|dx|,|dy|) steps leta hai.
void lineDDA(int x1, int y1, int x2, int y2) {
    int dx = x2-x1, dy = y2-y1;
    int steps = std::max(std::abs(dx), std::abs(dy));
    if (steps == 0) { putPixel(x1,y1); return; }
    float x = static_cast<float>(x1), y = static_cast<float>(y1);
    float sx = static_cast<float>(dx)/steps, sy = static_cast<float>(dy)/steps;
    for (int i=0; i<=steps; ++i) {
        putPixel(static_cast<int>(std::floor(x+0.5f)), static_cast<int>(std::floor(y+0.5f)));
        x += sx; y += sy;
    }
}

// Bresenham signed step aur error update se all-octant line banata hai.
void lineBresenham(int x1, int y1, int x2, int y2) {
    int dx = std::abs(x2-x1), sx = x1 < x2 ? 1 : -1;
    int dy = -std::abs(y2-y1), sy = y1 < y2 ? 1 : -1;
    int error = dx + dy;
    while (true) {
        putPixel(x1,y1);
        if (x1 == x2 && y1 == y2) break;
        int twice = 2*error;
        if (twice >= dy) { error += dy; x1 += sx; }
        if (twice <= dx) { error += dx; y1 += sy; }
    }
}

// Midpoint circle 8-way symmetry use karke outline banata hai.
void circleMidpoint(int cx, int cy, int radius) {
    if (radius < 0) return;
    int x=0, y=radius, decision=1-radius;
    while (x <= y) {
        putPixel(cx+x,cy+y); putPixel(cx-x,cy+y);
        putPixel(cx+x,cy-y); putPixel(cx-x,cy-y);
        putPixel(cx+y,cy+x); putPixel(cx-y,cy+x);
        putPixel(cx+y,cy-x); putPixel(cx-y,cy-x);
        ++x;
        if (decision < 0) decision += 2*x+1;
        else { --y; decision += 2*(x-y)+1; }
    }
}

// Filled midpoint circle har y par ek horizontal span draw karta hai.
void fillCircle(int cx, int cy, int radius) {
    if (radius < 0) return;
    int x=0, y=radius, decision=1-radius;
    while (x <= y) {
        fillRect(cx-x,cy+y,2*x+1,1); fillRect(cx-x,cy-y,2*x+1,1);
        fillRect(cx-y,cy+x,2*y+1,1); fillRect(cx-y,cy-x,2*y+1,1);
        ++x;
        if (decision < 0) decision += 2*x+1;
        else { --y; decision += 2*(x-y)+1; }
    }
}

// Scan-line fill har integer y par edge intersections sort karke spans bharta hai.
void scanlineFill(const transform::Vec2 *points, int count) {
    if (!points || count < 3) return;
    float minY=points[0].y, maxY=points[0].y;
    for (int i=1; i<count; ++i) {
        minY=std::min(minY,points[i].y); maxY=std::max(maxY,points[i].y);
    }
    std::vector<float> hits;
    for (int y=static_cast<int>(std::ceil(minY)); y<=static_cast<int>(std::floor(maxY)); ++y) {
        hits.clear();
        for (int i=0; i<count; ++i) {
            transform::Vec2 a=points[i], b=points[(i+1)%count];
            if ((a.y <= y && b.y > y) || (b.y <= y && a.y > y)) {
                float x=a.x+(static_cast<float>(y)-a.y)*(b.x-a.x)/(b.y-a.y);
                hits.push_back(x);
            }
        }
        std::sort(hits.begin(),hits.end());
        for (std::size_t i=0; i+1<hits.size(); i+=2) {
            int left=static_cast<int>(std::ceil(hits[i]));
            int right=static_cast<int>(std::floor(hits[i+1]));
            if (right >= left) fillRect(left,y,right-left+1,1);
        }
    }
}

// Polygon outline mein DDA ya Bresenham visibly select kiya ja sakta hai.
void outlinePolygon(const transform::Vec2 *points, int count, bool useDDA) {
    if (!points || count < 2) return;
    for (int i=0; i<count; ++i) {
        int j=(i+1)%count;
        int x1=static_cast<int>(std::floor(points[i].x+0.5f));
        int y1=static_cast<int>(std::floor(points[i].y+0.5f));
        int x2=static_cast<int>(std::floor(points[j].x+0.5f));
        int y2=static_cast<int>(std::floor(points[j].y+0.5f));
        if (useDDA) lineDDA(x1,y1,x2,y2); else lineBresenham(x1,y1,x2,y2);
    }
}

// Cubic Bezier formula sampled points ko DDA se join karti hai.
void bezier(const transform::Vec2 &p0, const transform::Vec2 &p1,
            const transform::Vec2 &p2, const transform::Vec2 &p3, int steps) {
    if (steps < 2) steps=2;
    transform::Vec2 old=p0;
    for (int i=1; i<=steps; ++i) {
        float t=static_cast<float>(i)/steps, u=1.0f-t;
        transform::Vec2 now(
            u*u*u*p0.x+3*u*u*t*p1.x+3*u*t*t*p2.x+t*t*t*p3.x,
            u*u*u*p0.y+3*u*u*t*p1.y+3*u*t*t*p2.y+t*t*t*p3.y);
        lineDDA(static_cast<int>(old.x+0.5f),static_cast<int>(old.y+0.5f),
                static_cast<int>(now.x+0.5f),static_cast<int>(now.y+0.5f));
        old=now;
    }
}

// GLUT bitmap text logical coordinates par render hota hai.
void drawText(int x, int y, const std::string &text, void *font) {
    if (!font) font=GLUT_BITMAP_8_BY_13;
    glRasterPos2i(x,y);
    for (std::size_t i=0; i<text.size(); ++i)
        glutBitmapCharacter(font,static_cast<unsigned char>(text[i]));
}

// Chhota 12x8 sprite par iterative 4-connected flood fill dikhate hain.
void floodFillSpriteDemo(int x, int y, int scale) {
    const int w=12, h=8;
    int grid[w*h];
    for (int i=0; i<w*h; ++i) grid[i]=0;
    for (int xx=0; xx<w; ++xx) { grid[xx]=1; grid[(h-1)*w+xx]=1; }
    for (int yy=0; yy<h; ++yy) { grid[yy*w]=1; grid[yy*w+w-1]=1; }
    for (int yy=2; yy<6; ++yy) grid[yy*w+6]=1;
    std::vector<int> queue;
    queue.push_back(1*w+1);
    int head=0;
    while (head < static_cast<int>(queue.size())) {
        int at=queue[head++], cx=at%w, cy=at/w;
        if (cx<0 || cx>=w || cy<0 || cy>=h || grid[at]!=0) continue;
        grid[at]=2;
        if (cx>0) queue.push_back(at-1);
        if (cx<w-1) queue.push_back(at+1);
        if (cy>0) queue.push_back(at-w);
        if (cy<h-1) queue.push_back(at+w);
    }
    for (int yy=0; yy<h; ++yy) for (int xx=0; xx<w; ++xx) {
        setColor(grid[yy*w+xx]==1 ? color(OUTLINE) :
                 (grid[yy*w+xx]==2 ? color(CYAN) : color(WHITE)));
        fillRect(x+xx*scale,y+yy*scale,scale,scale);
    }
}

} // namespace gfx
} // namespace pp
