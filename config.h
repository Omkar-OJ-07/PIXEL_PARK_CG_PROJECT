#ifndef PIXEL_PARK_CONFIG_H
#define PIXEL_PARK_CONFIG_H

#include <cstdlib>
#include <cmath>

// Shared project settings; yahan canvas, states aur palette ek jagah rakhe hain.
namespace pp {

const int CANVAS_W = 320;
const int CANVAS_H = 180;
const int WINDOW_W = 1280;
const int WINDOW_H = 720;
const float PI = 3.14159265358979323846f;
const float TWO_PI = 6.28318530717958647692f;

struct Color {
    float r, g, b;
    Color() : r(0), g(0), b(0) {}
    Color(float red, float green, float blue) : r(red), g(green), b(blue) {}
};

// Palette index ko ride aur park dono reuse karte hain.
enum ColorId {
    SKY, SKY_DARK, GRASS, GRASS_DARK, HILL, HILL_DARK, PATH, PATH_DARK,
    WHITE, BLACK, OUTLINE, RED, BLUE, GOLD, ORANGE, YELLOW, PURPLE,
    PINK, CYAN, GREEN, BROWN, WOOD, METAL, LIGHT, WATER, CLOUD,
    FLAG_SAFFRON, FLAG_WHITE, FLAG_GREEN, COLOR_COUNT
};

static const Color DAY_PALETTE[COLOR_COUNT] = {
    Color(0.35f,0.72f,0.94f), Color(0.12f,0.29f,0.55f),
    Color(0.25f,0.68f,0.28f), Color(0.12f,0.43f,0.19f),
    Color(0.31f,0.62f,0.30f), Color(0.18f,0.43f,0.25f),
    Color(0.78f,0.66f,0.45f), Color(0.55f,0.43f,0.29f),
    Color(0.96f,0.96f,0.88f), Color(0.06f,0.07f,0.10f),
    Color(0.10f,0.11f,0.14f), Color(0.89f,0.18f,0.16f),
    Color(0.12f,0.42f,0.88f), Color(1.00f,0.77f,0.12f),
    Color(0.98f,0.42f,0.12f), Color(1.00f,0.91f,0.28f),
    Color(0.53f,0.28f,0.77f), Color(0.96f,0.40f,0.63f),
    Color(0.20f,0.80f,0.88f), Color(0.10f,0.70f,0.38f),
    Color(0.45f,0.25f,0.13f), Color(0.64f,0.37f,0.17f),
    Color(0.52f,0.58f,0.64f), Color(1.00f,0.98f,0.72f),
    Color(0.15f,0.68f,0.83f), Color(1.00f,0.99f,0.94f),
    Color(1.00f,0.60f,0.12f), Color(0.95f,0.95f,0.90f),
    Color(0.12f,0.60f,0.27f)
};

static const Color NIGHT_PALETTE[COLOR_COUNT] = {
    Color(0.035f,0.055f,0.16f), Color(0.015f,0.025f,0.09f),
    Color(0.035f,0.22f,0.12f), Color(0.02f,0.13f,0.08f),
    Color(0.07f,0.22f,0.16f), Color(0.035f,0.12f,0.10f),
    Color(0.28f,0.25f,0.27f), Color(0.18f,0.16f,0.20f),
    Color(0.72f,0.79f,0.95f), Color(0.015f,0.02f,0.06f),
    Color(0.025f,0.035f,0.08f), Color(0.70f,0.11f,0.16f),
    Color(0.09f,0.25f,0.62f), Color(1.00f,0.68f,0.08f),
    Color(0.80f,0.30f,0.08f), Color(1.00f,0.84f,0.22f),
    Color(0.36f,0.19f,0.62f), Color(0.75f,0.28f,0.52f),
    Color(0.09f,0.57f,0.70f), Color(0.08f,0.45f,0.25f),
    Color(0.26f,0.15f,0.12f), Color(0.40f,0.23f,0.13f),
    Color(0.34f,0.42f,0.52f), Color(1.00f,0.91f,0.48f),
    Color(0.06f,0.31f,0.49f), Color(0.80f,0.86f,0.98f),
    Color(0.92f,0.48f,0.08f), Color(0.70f,0.75f,0.84f),
    Color(0.07f,0.40f,0.20f)
};

// Day ya night palette se requested RGB colour return hota hai.
inline Color color(ColorId id, bool night = false) {
    return night ? NIGHT_PALETTE[id] : DAY_PALETTE[id];
}

// Value ko safe minimum aur maximum ke beech clamp karte hain.
inline float clampf(float value, float low, float high) {
    return value < low ? low : (value > high ? high : value);
}

// Angle ko 0 se 2PI ke range mein normalize karte hain.
inline float wrapAngle(float angle) {
    while (angle < 0.0f) angle += TWO_PI;
    while (angle >= TWO_PI) angle -= TWO_PI;
    return angle;
}

enum Screen { MENU, INSTRUCTIONS, PARK, WHEEL, TRAIN, BOAT, BALLOON, MAGNET };
enum RideMotion { STOPPED, RUNNING, STOPPING, PAUSED };
enum GameState { READY, PLAYING, GAME_PAUSED, GAMEOVER };

} // namespace pp
#endif
