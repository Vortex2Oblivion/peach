#pragma once

#include "imgui.h"
#include "raylib.h"

namespace peach::math
{
    class Vector2 : public ::Vector2
    {
    public:
        explicit Vector2(float x = 0.0f, float y = 0.0f);
        explicit Vector2(::Vector2 vec);
        ~Vector2();

        void set(float x = 0.0f, float y = 0.0f);

        [[nodiscard]] float length() const;
        [[nodiscard]] float lengthSquared() const;
        [[nodiscard]] float dotProduct(::Vector2 vec) const;
        [[nodiscard]] float crossProduct(::Vector2 vec) const;
        [[nodiscard]] float distance(::Vector2 vec) const;
        [[nodiscard]] float distanceSquared(::Vector2 vec) const;
        [[nodiscard]] float angle(::Vector2 vec) const;
        [[nodiscard]] float lineAngle(::Vector2 vec) const;
        [[nodiscard]] Vector2 normalize() const;
        [[nodiscard]] Vector2 transform(const Matrix& mat) const;
        [[nodiscard]] Vector2 lerp(::Vector2 vec, float amount) const;
        [[nodiscard]] Vector2 reflect(::Vector2 normal) const;
        [[nodiscard]] Vector2 min(::Vector2 vec) const;
        [[nodiscard]] Vector2 max(::Vector2 vec) const;
        [[nodiscard]] Vector2 rotate(float radians) const;
        [[nodiscard]] Vector2 moveTowards(::Vector2 target, float maxDistance) const;
        [[nodiscard]] Vector2 invert() const;
        [[nodiscard]] Vector2 clamp(::Vector2 min, ::Vector2 max) const;
        [[nodiscard]] Vector2 clamp(float min, float max) const;
        [[nodiscard]] bool equals(::Vector2 vec) const;
        [[nodiscard]] Vector2 refract(::Vector2 n, float r) const;

        explicit operator ImVec2();

        Vector2& operator=(const ::Vector2& vec);
        bool operator==(const ::Vector2& vec) const;
        bool operator!=(const ::Vector2& vec) const;

        Vector2 operator+(const ::Vector2& vector2) const;
        Vector2 operator+(float num) const;

        Vector2 operator+=(const ::Vector2& vector2);
        Vector2 operator+=(float num);

        Vector2 operator-(const ::Vector2& vector2) const;
        Vector2 operator-(float num) const;

        Vector2 operator-=(const ::Vector2& vector2);
        Vector2 operator-=(float num);

        Vector2 operator*(const ::Vector2& vector2) const;
        Vector2 operator*(float num) const;

        Vector2 operator*=(const ::Vector2& vector2);
        Vector2 operator*=(float num);

        Vector2 operator/(const ::Vector2& vector2) const;
        Vector2 operator/(float num) const;

        Vector2 operator/=(const ::Vector2& vector2);
        Vector2 operator/=(float num);

        Vector2 operator%(const ::Vector2& vector2) const;
        Vector2 operator%(float num) const;

        Vector2 operator%=(const ::Vector2& vector2);
        Vector2 operator%=(float num);

        static Vector2 zero();
        static Vector2 one();
    };
}
