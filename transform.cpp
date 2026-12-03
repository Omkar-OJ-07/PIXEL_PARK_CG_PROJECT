#include "transform.h"

namespace pp {
namespace transform {

// Identity matrix object ko unchanged rakhta hai.
Mat3 identity() {
    Mat3 m = {{{1,0,0},{0,1,0},{0,0,1}}};
    return m;
}

// Translation matrix x aur y shift karti hai.
Mat3 translation(float tx, float ty) {
    Mat3 m = identity();
    m.m[0][2] = tx;
    m.m[1][2] = ty;
    return m;
}

// Rotation degrees ko radians mein badal kar matrix banati hai.
Mat3 rotation(float degrees) {
    float a = degrees * PI / 180.0f;
    float c = std::cos(a), s = std::sin(a);
    Mat3 m = {{{c,-s,0},{s,c,0},{0,0,1}}};
    return m;
}

// Scaling se object ka width aur height badalta hai.
Mat3 scaling(float sx, float sy) {
    Mat3 m = {{{sx,0,0},{0,sy,0},{0,0,1}}};
    return m;
}

// Reflection selected axis ke across mirror effect deta hai.
Mat3 reflection(bool acrossX, bool acrossY) {
    Mat3 m = identity();
    m.m[0][0] = acrossY ? -1.0f : 1.0f;
    m.m[1][1] = acrossX ? -1.0f : 1.0f;
    return m;
}

// Shear ek axis ko doosri axis ke proportion mein slant karta hai.
Mat3 shear(float shx, float shy) {
    Mat3 m = {{{1,shx,0},{shy,1,0},{0,0,1}}};
    return m;
}

// Matrix multiplication composite transformations ka order define karti hai.
Mat3 multiply(const Mat3 &a, const Mat3 &b) {
    Mat3 out = {};
    for (int r=0; r<3; ++r)
        for (int c=0; c<3; ++c)
            for (int k=0; k<3; ++k) out.m[r][c] += a.m[r][k] * b.m[k][c];
    return out;
}

// Homogeneous coordinate ke through ek vertex transform hota hai.
Vec2 apply(const Mat3 &m, const Vec2 &p) {
    float x = m.m[0][0]*p.x + m.m[0][1]*p.y + m.m[0][2];
    float y = m.m[1][0]*p.x + m.m[1][1]*p.y + m.m[1][2];
    float w = m.m[2][0]*p.x + m.m[2][1]*p.y + m.m[2][2];
    if (std::fabs(w) < 0.00001f) w = 1.0f;
    return Vec2(x/w, y/w);
}

// Pivot rotation: pehle pivot origin par, phir rotate, phir wapas.
Mat3 pivotRotation(float degrees, float px, float py) {
    Mat3 toOrigin = translation(-px, -py);
    Mat3 spin = rotation(degrees);
    Mat3 back = translation(px, py);
    return multiply(back, multiply(spin, toOrigin));
}

// Array ke sabhi vertices par same matrix apply hoti hai.
void applyToArray(const Mat3 &matrix, const Vec2 *input, Vec2 *output, int count) {
    for (int i=0; i<count; ++i) output[i] = apply(matrix, input[i]);
}

} // namespace transform
} // namespace pp
