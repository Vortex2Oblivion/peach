#pragma once

#include "raylib.h"

namespace peach::math
{
    class Vector4 : public ::Vector4
    {
    public:
        explicit Vector4(float x = 0.0f, float y = 0.0f, float z = 0.0f, float w = 0.0f);
        explicit Vector4(::Vector4 vec);
        ~Vector4();

        void set(float x = 0.0f, float y = 0.0f);

        [[nodiscard]] float length() const;
        [[nodiscard]] float lengthSquared() const;
        [[nodiscard]] float dotProduct(::Vector4 vec) const;
        [[nodiscard]] float distance(::Vector4 vec) const;
        [[nodiscard]] float distanceSquared(::Vector4 vec) const;
        [[nodiscard]] Vector4 normalize() const;
        [[nodiscard]] Vector4 lerp(::Vector4 vec, float amount) const;
        [[nodiscard]] Vector4 min(::Vector4 vec) const;
        [[nodiscard]] Vector4 max(::Vector4 vec) const;
        [[nodiscard]] Vector4 moveTowards(::Vector4 target, float maxDistance) const;
        [[nodiscard]] Vector4 invert() const;
        [[nodiscard]] bool equals(::Vector4 vec) const;

        Vector4& operator=(const ::Vector4& vec);
        bool operator==(const ::Vector4& vec) const;
        bool operator!=(const ::Vector4& vec) const;

        Vector4 operator+(const ::Vector4& Vector4) const;
        Vector4 operator+(float num) const;

        Vector4 operator+=(const ::Vector4& Vector4);
        Vector4 operator+=(float num);

        Vector4 operator-(const ::Vector4& Vector4) const;
        Vector4 operator-(float num) const;

        Vector4 operator-=(const ::Vector4& Vector4);
        Vector4 operator-=(float num);

        Vector4 operator*(const ::Vector4& Vector4) const;
        Vector4 operator*(float num) const;

        Vector4 operator*=(const ::Vector4& Vector4);
        Vector4 operator*=(float num);

        Vector4 operator/(const ::Vector4& Vector4) const;
        Vector4 operator/(float num) const;

        Vector4 operator/=(const ::Vector4& Vector4);
        Vector4 operator/=(float num);

        Vector4 operator%(const ::Vector4& Vector4) const;
        Vector4 operator%(float num) const;

        Vector4 operator%=(const ::Vector4& Vector4);
        Vector4 operator%=(float num);

        static Vector4 zero();
        static Vector4 one();
    };
}
