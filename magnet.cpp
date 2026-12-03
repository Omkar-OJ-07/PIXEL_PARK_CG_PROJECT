#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <GL/glut.h>
#include "magnet.h"
#include "gfx.h"
#include "ui.h"

namespace pp {
namespace magnet {

enum ItemType { NUT, GEAR, STEEL_STAR, IRON_BOMB, WOOD_BLOCK };
struct Item { float x,y,vx,vy; ItemType type; bool active; };
static Item items[16];
static GameState gameState=READY;
static float remaining=60, power=100, spawnClock=0, clockT=0, feedback=0;
static float magnetX=160, magnetY=125;
static bool fieldOn=false;
static int points=0, livesLeft=3, sessionBest=0, caughtValue=0;

// Weighted random item spawn aur initial falling speed set hota hai.
static void spawnItem(int i) {
    Item &it=items[i]; it.x=12.0f+static_cast<float>(std::rand()%296);
    it.y=170.0f+static_cast<float>(std::rand()%25); it.vx=0;
    it.vy=-(18.0f+static_cast<float>(std::rand()%18)+clockT*0.10f);
    int r=std::rand()%12;
    it.type=(r<3 ? NUT : r<6 ? GEAR : r<8 ? STEEL_STAR : r<10 ? IRON_BOMB : WOOD_BLOCK);
    it.active=true;
}

// Reset game timer, magnet, energy, lives aur object pool restore karta hai.
void reset() {
    gameState=READY; remaining=60; power=100; spawnClock=0; clockT=0; feedback=0;
    magnetX=160; magnetY=125; fieldOn=false; points=0; livesLeft=3; caughtValue=0;
    for (int i=0; i<16; ++i) items[i].active=false;
}

// Module startup par best score initialize hota hai.
void init() { sessionBest=0; reset(); }

// Game leave hone par current session reset hota hai, record retained hai.
void leave() { reset(); }

// Arrow keys magnet ko four directions mein bounded move karte hain.
void specialKey(int key) {
    if (gameState!=PLAYING) return;
    if (key==GLUT_KEY_LEFT) magnetX-=7;
    if (key==GLUT_KEY_RIGHT) magnetX+=7;
    if (key==GLUT_KEY_UP) magnetY+=7;
    if (key==GLUT_KEY_DOWN) magnetY-=7;
    magnetX=clampf(magnetX,12,308); magnetY=clampf(magnetY,48,150);
}

// Space magnetic field toggle karta hai, energy threshold 10 units hai.
void key(unsigned char key) {
    if (key=='\r' || key=='\n') { if (gameState==READY) gameState=PLAYING; return; }
    if (key>='A' && key<='Z') key=static_cast<unsigned char>(key-'A'+'a');
    if (key=='r') { reset(); return; }
    if (key=='p') {
        if (gameState==PLAYING) gameState=GAME_PAUSED;
        else if (gameState==GAME_PAUSED) gameState=PLAYING;
        return;
    }
    if (key==' ' && gameState==PLAYING) {
        if (fieldOn) fieldOn=false;
        else if (power>=10.0f) fieldOn=true;
    }
}

// Magnet radius ke andar magnetic items accelerate karte hain; wood ignore hota hai.
void update(float dt) {
    if (gameState!=PLAYING) return;
    remaining-=dt; clockT+=dt; spawnClock+=dt; feedback-=dt;
    if (fieldOn) {
        power-=25.0f*dt;
        if (power<=0) { power=0; fieldOn=false; }
    } else power=std::min(100.0f,power+15.0f*dt);
    if (remaining<=0 || livesLeft<=0) {
        remaining=std::max(0.0f,remaining); gameState=GAMEOVER;
        if (points>sessionBest) sessionBest=points;
        return;
    }
    float interval=std::max(0.52f,1.25f-clockT*0.009f);
    if (spawnClock>=interval) {
        spawnClock=0;
        for (int i=0; i<16; ++i) if (!items[i].active) { spawnItem(i); break; }
    }
    for (int i=0; i<16; ++i) if (items[i].active) {
        Item &it=items[i];
        if (fieldOn && it.type!=WOOD_BLOCK) {
            float dx=magnetX-it.x, dy=magnetY-it.y;
            float dist=std::sqrt(dx*dx+dy*dy);
            if (dist<78.0f && dist>0.01f) {
                float pull=95.0f*(1.0f-dist/78.0f);
                it.vx+=(dx/dist)*pull*dt; it.vy+=(dy/dist)*pull*dt;
            }
            if (dist<9.0f) {
                if (it.type==IRON_BOMB) livesLeft=std::max(0,livesLeft-1);
                else {
                    int award=(it.type==NUT ? 5 : it.type==GEAR ? 10 : 25);
                    points+=award; caughtValue=award;
                }
                feedback=0.50f; it.active=false; continue;
            }
        }
        it.vy-=12.0f*dt;
        it.x+=it.vx*dt; it.y+=it.vy*dt;
        it.vx*=std::max(0.0f,1.0f-dt*1.8f);
        if (it.y<14) it.active=false;
    }
}

// Item icons simple geometric shapes hain, external sprite ki zarurat nahi.
static void drawItem(const Item &it,bool night) {
    if (it.type==NUT) {
        gfx::setColor(color(METAL,night)); gfx::fillRect(static_cast<int>(it.x-3),static_cast<int>(it.y-3),7,7);
        gfx::setColor(color(WHITE,night)); gfx::putPixel(static_cast<int>(it.x),static_cast<int>(it.y+1));
    } else if (it.type==GEAR) {
        gfx::setColor(color(ORANGE,night)); gfx::fillRect(static_cast<int>(it.x-5),static_cast<int>(it.y-2),10,5);
        gfx::fillRect(static_cast<int>(it.x-2),static_cast<int>(it.y-5),5,10);
        gfx::setColor(color(OUTLINE,night)); gfx::fillCircle(static_cast<int>(it.x),static_cast<int>(it.y),2);
    } else if (it.type==STEEL_STAR) {
        gfx::setColor(color(CYAN,night)); gfx::fillRect(static_cast<int>(it.x-2),static_cast<int>(it.y-6),5,12);
        gfx::fillRect(static_cast<int>(it.x-6),static_cast<int>(it.y-2),13,5);
    } else if (it.type==IRON_BOMB) {
        gfx::setColor(color(BLACK,night)); gfx::fillCircle(static_cast<int>(it.x),static_cast<int>(it.y),5);
        gfx::setColor(color(RED,night)); gfx::fillRect(static_cast<int>(it.x-1),static_cast<int>(it.y+5),3,3);
    } else {
        gfx::setColor(color(BROWN,night)); gfx::fillRect(static_cast<int>(it.x-5),static_cast<int>(it.y-4),10,8);
        gfx::setColor(color(WHITE,night)); gfx::lineBresenham(static_cast<int>(it.x-4),static_cast<int>(it.y-3),
            static_cast<int>(it.x+3),static_cast<int>(it.y+2));
    }
}

// Draw screen mein field radius, crane, items, energy, timer aur lives show hote hain.
void draw(bool night) {
    gfx::setColor(color(SKY,night)); gfx::fillRect(0,12,320,151);
    gfx::setColor(color(GRASS_DARK,night)); gfx::fillRect(0,12,320,10);
    gfx::setColor(color(GRASS,night)); gfx::fillRect(0,22,320,3);
    gfx::setColor(color(METAL,night)); gfx::fillRect(20,158,280,4);
    gfx::fillRect(20,151,4,7); gfx::fillRect(296,151,4,7);
    gfx::setColor(color(OUTLINE,night));
    gfx::lineBresenham(static_cast<int>(magnetX),156,static_cast<int>(magnetX),static_cast<int>(magnetY+18));
    if (fieldOn) {
        gfx::setColor(Color(0.16f,0.65f,0.90f));
        int radius=75+static_cast<int>(3.0f*(0.5f+0.5f*std::sin(clockT*8)));
        gfx::circleMidpoint(static_cast<int>(magnetX),static_cast<int>(magnetY),radius);
        gfx::circleMidpoint(static_cast<int>(magnetX),static_cast<int>(magnetY),radius-5);
    }
    for (int i=0; i<16; ++i) if (items[i].active) drawItem(items[i],night);
    gfx::setColor(color(OUTLINE,night)); gfx::fillRect(static_cast<int>(magnetX-12),static_cast<int>(magnetY+7),24,8);
    gfx::setColor(color(RED,night)); gfx::fillRect(static_cast<int>(magnetX-10),static_cast<int>(magnetY+14),20,4);
    gfx::setColor(color(METAL,night)); gfx::fillRect(static_cast<int>(magnetX-3),static_cast<int>(magnetY-5),6,12);
    gfx::setColor(color(CYAN,night)); gfx::fillRect(static_cast<int>(magnetX-9),static_cast<int>(magnetY-8),18,5);
    gfx::setColor(color(WHITE,night));
    gfx::drawText(7,151,"SCORE "+std::to_string(points));
    gfx::drawText(105,151,"TIME "+std::to_string(static_cast<int>(remaining+0.9f)));
    gfx::drawText(225,151,"LIVES "+std::to_string(livesLeft));
    gfx::setColor(color(OUTLINE,night)); gfx::fillRect(8,31,82,7);
    gfx::setColor(color(GOLD,night)); gfx::fillRect(9,32,static_cast<int>(80*power/100.0f),5);
    gfx::setColor(color(WHITE,night)); gfx::drawText(8,41,"ENERGY");
    gfx::drawText(59,41,fieldOn ? "ON" : "OFF");
    if (feedback>0) {
        gfx::setColor(color(YELLOW,night)); gfx::drawText(static_cast<int>(magnetX+12),
            static_cast<int>(magnetY+10),caughtValue>0 ? "+"+std::to_string(caughtValue) : "-LIFE");
    }
    if (gameState==READY) {
        ui::panel(47,64,226,61,night); ui::label(70,108,"READY - CATCH METAL ITEMS",night,true);
        ui::label(61,91,"Nut+5 Gear+10 Steel+25",night);
        ui::label(61,78,"Bomb: -1 life  Wood: immune",night);
        ui::label(106,66,"PRESS ENTER",night,true);
    } else if (gameState==GAME_PAUSED) {
        ui::panel(105,77,110,31,night); ui::label(130,90,"PAUSED",night,true);
    } else if (gameState==GAMEOVER) {
        ui::panel(72,64,176,56,night); ui::label(121,100,"GAME OVER",night,true);
        ui::label(94,84,"SCORE: "+std::to_string(points),night);
        ui::label(94,70,"BEST: "+std::to_string(sessionBest),night);
    }
    ui::header("MAGNET CATCH","ENTER  ARROWS  SPACE FIELD",night);
    ui::footer("ESC menu  H help  N day/night",night);
}

// Public getters HUD aur session record ko expose karte hain.
int score() { return points; }
int best() { return sessionBest; }
int lives() { return livesLeft; }
float energy() { return power; }
float timeLeft() { return remaining; }
GameState state() { return gameState; }

} // namespace magnet
} // namespace pp
