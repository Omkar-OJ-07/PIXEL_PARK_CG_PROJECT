#include <cstdlib>
#include <ctime>
#include <GL/glut.h>
#include "app.h"
#include "config.h"
#include "gfx.h"
#include "ui.h"
#include "clip.h"
#include "park.h"
#include "wheel.h"
#include "train.h"
#include "boat.h"
#include "balloon.h"
#include "magnet.h"
#include <string>

namespace pp {
namespace app {

static Screen currentScreen=MENU;
static bool nightMode=false, helpVisible=false, clipVisible=false;
static bool sceneryEnabled=true, sceneryPaused=false;
static bool keyDown[256]={false}, specialDown[256]={false};
static int keyStamp[256], specialStamp[256];
static int menuChoice=0, previousTime=0;
static float sceneClock=0;

// Input arrays ko screen switch par clear karke stale movement rok dete hain.
static void clearKeys() {
    for (int i=0; i<256; ++i) { keyDown[i]=false; specialDown[i]=false; }
}

// GLUT classic mein key-up callback standard nahi, isliye press ko frame impulse treat karte hain.
static bool acceptKey(unsigned char key) {
    int k=static_cast<unsigned char>(key);
    int now=glutGet(GLUT_ELAPSED_TIME);
    if (now-keyStamp[k]<160) return false;
    keyStamp[k]=now; keyDown[k]=true;
    return true;
}

// Special arrow repeat ko short debounce se filter karte hain.
static bool acceptSpecial(int key) {
    int k=key%256, now=glutGet(GLUT_ELAPSED_TIME);
    if (now-specialStamp[k]<160) return false;
    specialStamp[k]=now; specialDown[k]=true;
    return true;
}

// Screen change par games reset hote hain; rides apni state preserve karte hain.
static void changeScreen(Screen next) {
    if (currentScreen==BALLOON && next!=BALLOON) balloon::leave();
    if (currentScreen==MAGNET && next!=MAGNET) magnet::leave();
    currentScreen=next; helpVisible=false; clipVisible=false; clearKeys();
}

// Ride state ko compact HUD text mein convert karta hai.
static std::string motionName(RideMotion s) {
    if (s==RUNNING) return "RUNNING";
    if (s==STOPPING) return "STOPPING";
    if (s==PAUSED) return "PAUSED";
    return "STOPPED";
}

// Overview mein short state text se teeno ride HUD ek line mein fit hote hain.
static std::string shortMotionName(RideMotion s) {
    if (s==RUNNING) return "RUN";
    if (s==STOPPING) return "EASE";
    if (s==PAUSED) return "PAUS";
    return "STOP";
}

// Menu selection index screen IDs mein map hota hai.
static void chooseMenu() {
    if (menuChoice==0) changeScreen(PARK);
    else if (menuChoice==1) changeScreen(WHEEL);
    else if (menuChoice==2) changeScreen(TRAIN);
    else if (menuChoice==3) changeScreen(BOAT);
    else if (menuChoice==4) changeScreen(BALLOON);
    else if (menuChoice==5) changeScreen(MAGNET);
    else if (menuChoice==6) changeScreen(INSTRUCTIONS);
    else std::exit(0);
}

// Menu par park preview, selection list aur keyboard hints dikhte hain.
static void drawMenu() {
    park::draw(nightMode,sceneClock);
    wheel::draw(nightMode,74,91,0.55f);
    train::draw(nightMode,169,88,0.43f);
    boat::draw(nightMode,261,92,0.54f);
    ui::panel(86,33,148,116,nightMode);
    ui::shadowText(109,132,"PIXEL PARK",nightMode,true);
    ui::shadowText(104,120,"INTERACTIVE ARCADE",nightMode);
    const char *items[8]={"0  Park Overview","1  Magic Wheel","2  Crazy Train","3  Swinging Boat",
                          "4  Balloon Pop","5  Magnet Catch","I  Instructions","ESC  Exit"};
    for (int i=0; i<8; ++i) {
        int y=104-i*10;
        if (i==menuChoice) { gfx::setColor(color(ORANGE,nightMode)); gfx::fillRect(96,y-2,128,9); }
        gfx::setColor(color(i==menuChoice ? BLACK : WHITE,nightMode));
        gfx::drawText(103,y,items[i]);
    }
    ui::footer("UP/DOWN+ENTER  |  0-5  |  N day/night",nightMode);
}

// Tiny transformation lab ek hi triangle par six homogeneous matrices dikhata hai.
static void drawTransformLab() {
    transform::Vec2 tri[3]={transform::Vec2(0,0),transform::Vec2(8,0),transform::Vec2(4,8)};
    const char *names[6]={"T","R","S","F","H","P"};
    for (int i=0; i<6; ++i) {
        transform::Mat3 effect=transform::identity();
        if (i==1) effect=transform::rotation(35);
        if (i==2) effect=transform::scaling(1.25f,0.72f);
        if (i==3) effect=transform::reflection(true,false);
        if (i==4) effect=transform::shear(0.55f,0.0f);
        if (i==5) effect=transform::pivotRotation(35,4,4);
        transform::Mat3 place=transform::translation(170+i*18,28);
        transform::Mat3 combined=transform::multiply(place,effect);
        transform::Vec2 out[3]; transform::applyToArray(combined,tri,out,3);
        gfx::setColor(color(i%2 ? CYAN : GOLD,nightMode)); gfx::scanlineFill(out,3);
        gfx::setColor(color(WHITE,nightMode)); gfx::outlinePolygon(out,3);
        gfx::drawText(173+i*18,21,names[i]);
    }
    gfx::setColor(color(WHITE,nightMode)); gfx::drawText(276,45,"FILL");
    gfx::floodFillSpriteDemo(278,25,2);
}

// Instructions screen syllabus aur practical controls ko 2 columns mein rakhta hai.
static void drawInstructions() {
    gfx::setColor(color(SKY,nightMode)); gfx::fillRect(0,0,320,180);
    gfx::setColor(color(GRASS,nightMode)); gfx::fillRect(0,0,320,24);
    ui::header("INSTRUCTIONS","PIXEL PARK - QUICK GUIDE",nightMode);
    ui::panel(7,20,151,137,nightMode); ui::panel(162,20,151,137,nightMode);
    ui::label(15,144,"NAVIGATION",nightMode,true);
    ui::label(15,130,"0 Park  1 Wheel",nightMode);
    ui::label(15,118,"2 Train  3 Boat",nightMode);
    ui::label(15,106,"4 Balloon  5 Magnet",nightMode);
    ui::label(15,94,"I help  ESC back",nightMode);
    ui::label(15,78,"GLOBAL",nightMode,true);
    ui::label(15,65,"H overlay  N night",nightMode);
    ui::label(15,52,"C clip  A scenery",nightMode);
    ui::label(15,39,"S start/stop  P",nightMode);
    ui::label(15,26,"R reset  D reverse",nightMode);
    ui::label(170,144,"GAMES",nightMode,true);
    ui::label(170,130,"ENTER start  P",nightMode);
    ui::label(170,118,"R restart  arrows",nightMode);
    ui::label(170,106,"SPACE fire / field",nightMode);
    ui::label(170,90,"RASTER + GRAPHICS",nightMode,true);
    ui::label(170,77,"DDA / Bresenham",nightMode);
    ui::label(170,64,"Midpoint scanline",nightMode);
    ui::label(170,51,"Bezier C-S S-H",nightMode);
    drawTransformLab();
    ui::footer("ESC back  |  H help  |  N day/night",nightMode);
}

// Help overlay current screen ko replace nahi karta, sirf controls explain karta hai.
static void drawHelp() {
    ui::panel(46,56,228,72,nightMode);
    ui::label(65,111,"QUICK HELP",nightMode,true);
    ui::label(61,96,"ESC menu  H close  N night",nightMode);
    ui::label(61,82,"Rides: S/P  +/-  R reset  D reverse",nightMode);
    ui::label(61,68,"Games: ENTER  arrows  SPACE  P/R",nightMode);
}

// Ride screen common background, ride artwork aur state HUD render karta hai.
static void drawRideScreen() {
    park::draw(nightMode,sceneClock);
    if (currentScreen==WHEEL) {
        wheel::draw(nightMode,160,94,1.0f);
        ui::header("MAGIC WHEEL",motionName(wheel::motion())+"  SPD "+std::to_string(wheel::speedLevel())+
                   "  DIR "+(wheel::direction()>0 ? "CW" : "CCW"),nightMode);
    } else if (currentScreen==TRAIN) {
        train::draw(nightMode,160,94,1.0f);
        ui::header("CRAZY TRAIN",motionName(train::motion())+"  SPD "+std::to_string(train::speedLevel())+
                   "  DIR "+(train::direction()>0 ? "FWD" : "REV"),nightMode);
    } else {
        boat::draw(nightMode,160,112,1.0f);
        ui::header("SWINGING BOAT",motionName(boat::motion())+"  SPD "+std::to_string(boat::speedLevel()),nightMode);
    }
    if (currentScreen==BOAT) ui::footer("ESC menu  S/P  +/-  R reset  C clip",nightMode);
    else ui::footer("ESC menu  S/P  +/-  R  D  C clip",nightMode);
}

// Park overview teenon ride state ko ek hi shared instance se draw karta hai.
static void drawPark() {
    park::draw(nightMode,sceneClock);
    wheel::draw(nightMode,67,88,0.58f);
    train::draw(nightMode,169,88,0.48f);
    boat::draw(nightMode,267,91,0.57f);
    ui::shadowText(44,48,"WHEEL",nightMode); ui::shadowText(150,48,"TRAIN",nightMode); ui::shadowText(250,48,"BOAT",nightMode);
    ui::header("PARK OVERVIEW","3 RIDES LIVE",nightMode);
    ui::shadowText(5,149,"W:"+shortMotionName(wheel::motion())+" L"+std::to_string(wheel::speedLevel())+(wheel::direction()>0 ? " CW" : " CCW"),nightMode);
    ui::shadowText(112,149,"T:"+shortMotionName(train::motion())+" L"+std::to_string(train::speedLevel())+(train::direction()>0 ? " FWD" : " REV"),nightMode);
    ui::shadowText(236,149,"B:"+shortMotionName(boat::motion())+" L"+std::to_string(boat::speedLevel()),nightMode);
    ui::shadowText(8,38,"S all  P pause  A scenery",nightMode);
    ui::footer("ESC menu  +/-  D rev  R reset  C clip",nightMode);
}

// App startup sab modules ko ek baar initialize karta hai.
void init() {
    std::srand(static_cast<unsigned int>(std::time(0)));
    for (int i=0; i<256; ++i) { keyStamp[i]=-1000; specialStamp[i]=-1000; }
    park::init(); wheel::init(); train::init(); boat::init(); balloon::init(); magnet::init();
    previousTime=glutGet(GLUT_ELAPSED_TIME);
}

// Display callback active screen select karke double-buffered frame draw karta hai.
void display() {
    gfx::beginFrame(color(SKY,nightMode));
    if (currentScreen==MENU) drawMenu();
    else if (currentScreen==INSTRUCTIONS) drawInstructions();
    else if (currentScreen==PARK) drawPark();
    else if (currentScreen==WHEEL || currentScreen==TRAIN || currentScreen==BOAT) drawRideScreen();
    else if (currentScreen==BALLOON) balloon::draw(nightMode);
    else if (currentScreen==MAGNET) magnet::draw(nightMode);
    if (clipVisible && (currentScreen==PARK || currentScreen==WHEEL || currentScreen==TRAIN || currentScreen==BOAT))
        clipping::drawDemo(nightMode);
    if (helpVisible) drawHelp();
    glutSwapBuffers();
}

// Resize callback aspect ratio ko logical canvas ke saath preserve karta hai.
void reshape(int width,int height) { gfx::reshape(width,height); }

// Park S command pehle check karta hai koi ride move kar rahi hai ya nahi.
static void parkStartStop() {
    bool anyMoving=(wheel::motion()==RUNNING || wheel::motion()==STOPPING ||
                    train::motion()==RUNNING || train::motion()==STOPPING ||
                    boat::motion()==RUNNING || boat::motion()==STOPPING);
    if (anyMoving) {
        if (wheel::motion()==RUNNING) wheel::key('s');
        if (train::motion()==RUNNING) train::key('s');
        if (boat::motion()==RUNNING) boat::key('s');
    } else {
        if (wheel::motion()==STOPPED) wheel::key('s');
        if (train::motion()==STOPPED) train::key('s');
        if (boat::motion()==STOPPED) boat::key('s');
    }
}

// Park P command pause/resume rides aur scenery ko group mein toggle karta hai.
static void parkPause() {
    bool resume=(wheel::motion()==PAUSED || train::motion()==PAUSED || boat::motion()==PAUSED);
    if (resume) {
        if (wheel::motion()==PAUSED) wheel::key('p');
        if (train::motion()==PAUSED) train::key('p');
        if (boat::motion()==PAUSED) boat::key('p');
    } else {
        if (wheel::motion()==RUNNING || wheel::motion()==STOPPING) wheel::key('p');
        if (train::motion()==RUNNING || train::motion()==STOPPING) train::key('p');
        if (boat::motion()==RUNNING || boat::motion()==STOPPING) boat::key('p');
    }
    sceneryPaused=!sceneryPaused;
}

// Active ride screen key ko us ride module tak forward karta hai.
static void rideKey(unsigned char key) {
    if (currentScreen==WHEEL) wheel::key(key);
    else if (currentScreen==TRAIN) train::key(key);
    else if (currentScreen==BOAT) boat::key(key);
}

// Keyboard callback global keys, menu, park, rides aur game actions dispatch karta hai.
void keyboard(unsigned char raw,int,int) {
    if (!acceptKey(raw)) return;
    unsigned char key=raw;
    if (key>='A' && key<='Z') key=static_cast<unsigned char>(key-'A'+'a');
    if (key==27) {
        if (currentScreen==MENU) std::exit(0);
        changeScreen(MENU); return;
    }
    if (key=='h') { helpVisible=!helpVisible; keyDown[raw]=false; return; }
    if (key=='n') { nightMode=!nightMode; keyDown[raw]=false; return; }
    if (key=='i' && currentScreen==MENU) { changeScreen(INSTRUCTIONS); return; }
    if (currentScreen==MENU) {
        if (raw>='0' && raw<='5') { menuChoice=raw-'0'; chooseMenu(); }
        else if (key=='\r' || key=='\n') chooseMenu();
    } else if (currentScreen==PARK) {
        if (key=='a') sceneryEnabled=!sceneryEnabled;
        else if (key=='c') clipVisible=!clipVisible;
        else if (key=='s') parkStartStop();
        else if (key=='p') parkPause();
        else if (key=='d') { wheel::key('d'); train::key('d'); }
        else if (key=='r') { wheel::reset(); train::reset(); boat::reset(); }
        else if (key=='+' || key=='=') { wheel::key('+'); train::key('+'); boat::key('+'); }
        else if (key=='-') { wheel::key('-'); train::key('-'); boat::key('-'); }
    } else if (currentScreen==WHEEL || currentScreen==TRAIN || currentScreen==BOAT) {
        if (key=='c') clipVisible=!clipVisible;
        else rideKey(key);
    } else if (currentScreen==BALLOON) balloon::key(raw);
    else if (currentScreen==MAGNET) magnet::key(raw);
    keyDown[raw]=false;
}

// Arrow callback menu navigation aur active game movement ke liye hai.
void special(int key,int,int) {
    if (!acceptSpecial(key)) return;
    if (currentScreen==MENU) {
        if (key==GLUT_KEY_UP) menuChoice=(menuChoice+7)%8;
        else if (key==GLUT_KEY_DOWN) menuChoice=(menuChoice+1)%8;
    } else if (currentScreen==BALLOON) balloon::specialKey(key);
    else if (currentScreen==MAGNET) magnet::specialKey(key);
    specialDown[key%256]=false;
}

// Timer delta-time clamp karta hai aur sirf visible ride/game ko update karta hai.
void timer(int) {
    int now=glutGet(GLUT_ELAPSED_TIME);
    float dt=static_cast<float>(now-previousTime)/1000.0f;
    previousTime=now;
    dt=clampf(dt,0.0f,0.05f);
    bool attractionScreen=(currentScreen==PARK || currentScreen==WHEEL ||
                           currentScreen==TRAIN || currentScreen==BOAT || currentScreen==MENU);
    if (attractionScreen && sceneryEnabled && !sceneryPaused) {
        sceneClock+=dt;
        park::update(dt,true);
    }
    if (currentScreen==PARK) { wheel::update(dt); train::update(dt); boat::update(dt); }
    else if (currentScreen==WHEEL) wheel::update(dt);
    else if (currentScreen==TRAIN) train::update(dt);
    else if (currentScreen==BOAT) boat::update(dt);
    else if (currentScreen==BALLOON) balloon::update(dt);
    else if (currentScreen==MAGNET) magnet::update(dt);
    glutPostRedisplay();
    glutTimerFunc(16,timer,0);
}

} // namespace app
} // namespace pp
