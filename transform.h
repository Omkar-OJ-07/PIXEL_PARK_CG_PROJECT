#ifndef PIXEL_PARK_TRANSFORM_H
#define PIXEL_PARK_TRANSFORM_H
// 3x3 homogeneous transformation math ka public interface.

#include "config.h"

namespace pp {
namespace transform {

struct Vec2 {
    float x, y;
    Vec2() : x(0), y(0) {}
    Vec2(float px, float py) : x(px), y(py) {}
};

struct Mat3 {
    float m[3][3];
};

Mat3 identity();
Mat3 translation(float tx, float ty);
Mat3 rotation(float degrees);
Mat3 scaling(float sx, float sy);
Mat3 reflection(bool acrossX, bool acrossY);
Mat3 shear(float shx, float shy);
Mat3 multiply(const Mat3 &a, const Mat3 &b);
Vec2 apply(const Mat3 &matrix, const Vec2 &point);
Mat3 pivotRotation(float degrees, float px, float py);
void applyToArray(const Mat3 &matrix, const Vec2 *input, Vec2 *output, int count);

} // namespace transform
} // namespace pp
#endif
