#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <GL/glut.h>
#include "balloon.h"
#include "gfx.h"
#include "ui.h"

namespace pp {
namespace balloon {

struct Balloon { float x,y,baseX,speed,phase,radius; int type; bool active; };
struct Dart { float x,y,oldY; bool active; };
static Balloon balloons[12];
static Dart darts[5];
static GameState gameState=READY;
static float remaining=60.0f, fireCooldown=0.0f, spawnClock=0.0f, gameClock=0.0f;
static float launcherX=160.0f, burstX=0, burstY=0, burstTime=0;
static int points=0, sessionBest=0;

// Random balloon ko screen ke neeche type-specific speed ke saath set karta hai.
static void spawnBalloon(int index) {
    Balloon &b=balloons[index];
    b.baseX=12.0f+static_cast<float>(std::rand()%296);
    b.x=b.baseX;
    b.y=-static_cast<float>(std::rand()%55);
    b.type=std::rand()%10;
    if (b.type<4) b.type=0;
    else if (b.type<7) b.type=1;
    else if (b.type<9) b.type=2;
    else b.type=3;
    b.radius=(b.type==2 ? 4.0f : 6.0f);
    b.speed=(b.type==2 ? 37.0f : 18.0f+static_cast<float>(std::rand()%13));
    b.phase=static_cast<float>(std::rand()%628)/100.0f;
    b.active=true;
}

// Reset score, timer, darts aur balloons ko READY mode mein laata hai.
void reset() {
    gameState=READY; remaining=60.0f; fireCooldown=0; spawnClock=0; gameClock=0;
    launcherX=160; points=0; burstTime=0;
    for (int i=0; i<5; ++i) darts[i].active=false;
    for (int i=0; i<12; ++i) { balloons[i].active=false; spawnBalloon(i); balloons[i].y-=35.0f+i*11.0f; }
}

// Init session best preserve karta hai, new session state ready hota hai.
void init() { sessionBest=0; reset(); }

// Game leave hone par current run reset hota hai, session best safe rehta hai.
void leave() { reset(); }

// Launcher arrow input discrete step mein left/right move karta hai.
void specialKey(int key) {
    if (gameState!=PLAYING) return;
    if (key==GLUT_KEY_LEFT) launcherX-=8.0f;
    if (key==GLUT_KEY_RIGHT) launcherX+=8.0f;
    launcherX=clampf(launcherX,8.0f,312.0f);
}

// Space dart fire karta hai, Enter start, P pause aur R full reset.
void key(unsigned char key) {
    if (key=='\r' || key=='\n') { if (gameState==READY) gameState=PLAYING; return; }
    if (key>='A' && key<='Z') key=static_cast<unsigned char>(key-'A'+'a');
    if (key=='r') { reset(); return; }
    if (key=='p') {
        if (gameState==PLAYING) gameState=GAME_PAUSED;
        else if (gameState==GAME_PAUSED) gameState=PLAYING;
        return;
    }
    if (key==' ' && gameState==PLAYING && fireCooldown<=0.0f) {
        for (int i=0; i<5; ++i) if (!darts[i].active) {
            darts[i].active=true; darts[i].x=launcherX; darts[i].y=43; darts[i].oldY=43;
            fireCooldown=0.25f; break;
        }
    }
}

// Point-to-segment distance swept collision tunnelling ko rokta hai.
static bool sweptHit(const Dart &d,const Balloon &b) {
    float dy=d.y-d.oldY;
    float t=std::fabs(dy)>0.0001f ? (b.y-d.oldY)/dy : 0.0f;
    t=clampf(t,0.0f,1.0f);
    float px=d.x, py=d.oldY+t*dy;
    float dx=px-b.x, ey=py-b.y;
    return dx*dx+ey*ey <= (b.radius+2.0f)*(b.radius+2.0f);
}

// Game update delta-time se timer, balloons, darts aur scoring update karta hai.
void update(float dt) {
    if (gameState!=PLAYING) return;
    remaining-=dt; gameClock+=dt;
    fireCooldown-=dt; burstTime-=dt;
    if (remaining<=0.0f) {
        remaining=0; gameState=GAMEOVER;
        if (points>sessionBest) sessionBest=points;
        return;
    }
    spawnClock+=dt;
    float interval=std::max(0.55f,1.45f-gameClock*0.012f);
    if (spawnClock>=interval) {
        spawnClock=0;
        for (int i=0; i<12; ++i) if (!balloons[i].active) { spawnBalloon(i); break; }
    }
    for (int i=0; i<12; ++i) if (balloons[i].active) {
        Balloon &b=balloons[i];
        b.y+=b.speed*(1.0f+gameClock*0.0015f)*dt;
        b.x=b.baseX+std::sin(gameClock*1.8f+b.phase)*9.0f;
        if (b.y>158) spawnBalloon(i);
    }
    for (int i=0; i<5; ++i) if (darts[i].active) {
        Dart &d=darts[i]; d.oldY=d.y; d.y+=145.0f*dt;
        if (d.y>160) { d.active=false; continue; }
        for (int j=0; j<12; ++j) if (balloons[j].active && sweptHit(d,balloons[j])) {
            int award=(balloons[j].type==0 ? 10 : balloons[j].type==1 ? 15 :
                       balloons[j].type==2 ? 30 : -20);
            points=std::max(0,points+award);
            burstX=balloons[j].x; burstY=balloons[j].y; burstTime=0.22f;
            balloons[j].active=false; d.active=false; break;
        }
    }
}

// Balloon color/type aur string se visual category show hoti hai.
static void drawOneBalloon(const Balloon &b,bool night) {
    Color c=(b.type==0 ? color(RED,night) : b.type==1 ? color(BLUE,night) :
             b.type==2 ? color(GOLD,night) : color(BLACK,night));
    gfx::setColor(c); gfx::fillCircle(static_cast<int>(b.x),static_cast<int>(b.y),static_cast<int>(b.radius));
    gfx::setColor(color(WHITE,night)); gfx::putPixel(static_cast<int>(b.x-2),static_cast<int>(b.y+2));
    gfx::setColor(color(OUTLINE,night)); gfx::lineBresenham(static_cast<int>(b.x),
        static_cast<int>(b.y-b.radius),static_cast<int>(b.x+1),static_cast<int>(b.y-b.radius-5));
}

// Ready/play/gameover rendering ek hi screen par clear HUD ke saath hota hai.
void draw(bool night) {
    gfx::setColor(color(GRASS,night)); gfx::fillRect(0,12,320,151);
    gfx::setColor(color(GRASS_DARK,night)); gfx::fillRect(0,20,320,3);
    gfx::setColor(color(OUTLINE,night)); gfx::fillRect(0,12,320,8);
    for (int i=0; i<12; ++i) if (balloons[i].active) drawOneBalloon(balloons[i],night);
    gfx::setColor(color(OUTLINE,night)); gfx::fillRect(static_cast<int>(launcherX-8),19,16,10);
    gfx::setColor(color(METAL,night)); gfx::fillRect(static_cast<int>(launcherX-2),28,4,10);
    gfx::setColor(color(RED,night)); gfx::fillRect(static_cast<int>(launcherX-3),38,6,5);
    for (int i=0; i<5; ++i) if (darts[i].active) {
        gfx::setColor(color(WHITE,night)); gfx::fillRect(static_cast<int>(darts[i].x),static_cast<int>(darts[i].y-6),2,6);
    }
    if (burstTime>0) {
        gfx::setColor(color(YELLOW,night)); gfx::circleMidpoint(static_cast<int>(burstX),static_cast<int>(burstY),
            3+static_cast<int>((0.22f-burstTime)*24));
    }
    gfx::setColor(color(WHITE,night));
    gfx::drawText(7,151,"S:"+std::to_string(points));
    gfx::drawText(123,151,"T:"+std::to_string(static_cast<int>(remaining+0.9f)));
    gfx::drawText(235,151,"B:"+std::to_string(sessionBest));
    if (gameState==READY) {
        ui::panel(52,62,216,60,night); ui::label(70,105,"READY - POP BALLOONS",night,true);
        ui::label(65,88,"Red+10 Blue+15 Gold+30",night);
        ui::label(65,75,"Bomb-20; avoid black",night);
        ui::label(103,64,"PRESS ENTER",night,true);
    } else if (gameState==GAME_PAUSED) {
        ui::panel(105,75,110,34,night); ui::label(130,91,"PAUSED",night,true);
    } else if (gameState==GAMEOVER) {
        ui::panel(75,65,170,53,night); ui::label(110,98,"TIME UP!",night,true);
        ui::label(94,82,"SCORE: "+std::to_string(points),night);
        ui::label(104,69,"BEST: "+std::to_string(sessionBest),night);
    }
    ui::header("BALLOON POP","ENTER  ARROWS  SPACE",night);
    ui::footer("ESC menu  H help  N day/night",night);
}

// Score getters result overlay aur application ke liye hain.
int score() { return points; }
int best() { return sessionBest; }
float timeLeft() { return remaining; }
GameState state() { return gameState; }

} // namespace balloon
} // namespace pp
