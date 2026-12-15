#ifndef _VECTOR2_H_
#define _VECTOR2_H_

#include <cmath>

namespace HollowKatana {
class Vector2 {
public:
    float x = 0.0f;
    float y = 0.0f;

    Vector2() = default;
    ~Vector2() = default;

    Vector2(float x, float y) : x(x), y(y) {}

    Vector2 operator+(const Vector2& vec) const {
        return Vector2(x + vec.x, y + vec.y);
    }
    Vector2 operator+=(const Vector2& vec) {
        x += vec.x; y += vec.y;
        return *this;
    }
    Vector2 operator-(const Vector2& vec) const {
        return Vector2(x - vec.x, y - vec.y);
    }
    Vector2 operator-=(const Vector2& vec) {
        x -= vec.x; y -= vec.y;
        return *this;
    }
    Vector2 operator*(float scalar) const {
        return Vector2(x * scalar, y * scalar);
    }
    Vector2 operator*=(float scalar) {
        x *= scalar; y *= scalar;
        return *this;
    }
    Vector2 operator/(float scalar) const {
        return Vector2(x / scalar, y / scalar);
    }
    Vector2 operator/=(float scalar) {
        x /= scalar; y /= scalar;
        return *this;
    }
    float operator*(const Vector2& vec) const {
        return x * vec.x + y * vec.y;
    }
    float length() const {
        return std::sqrt(x * x + y * y);
    };
    Vector2 normalized() const {
        float len = length();
        if (len == 0) return Vector2(0, 0);
        return Vector2(x / len, y / len);
    };
};
} // namespace HollowKatana

#endif // _VECTOR2_H_