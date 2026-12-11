#pragma once

#include "raylib.h"
#include "raymath.h"

namespace peach::math
{
    class Vector3 : public ::Vector3
    {
    public:
        explicit Vector3(float x = 0.0f, float y = 0.0f, float z = 0.0f);
        explicit Vector3(::Vector3 vec);
        ~Vector3();

        void set(float x = 0.0f, float y = 0.0f);

        [[nodiscard]] float length() const;
        [[nodiscard]] float lengthSquared() const;
        [[nodiscard]] float dotProduct(::Vector3 vec) const;
        [[nodiscard]] Vector3 crossProduct(::Vector3 vec) const;
        [[nodiscard]] Vector3 perpendicular() const;
        [[nodiscard]] float distance(::Vector3 vec) const;
        [[nodiscard]] float distanceSquared(::Vector3 vec) const;
        [[nodiscard]] float angle(::Vector3 vec) const;
        [[nodiscard]] Vector3 normalize() const;
        [[nodiscard]] Vector3 project(::Vector3 vec) const;
        [[nodiscard]] Vector3 reject(::Vector3 vec) const;
        void orthoNormalize(::Vector3* vec);
        [[nodiscard]] Vector3 transform(const Matrix& mat) const;
        [[nodiscard]] Vector3 lerp(::Vector3 vec, float amount) const;
        [[nodiscard]] Vector3 cubicHermite(::Vector3 tangent1, ::Vector3 v2, ::Vector3 tangent2, float amount) const;
        [[nodiscard]] Vector3 reflect(::Vector3 normal) const;
        [[nodiscard]] Vector3 min(::Vector3 vec) const;
        [[nodiscard]] Vector3 max(::Vector3 vec) const;
        [[nodiscard]] Vector3 barycenter(::Vector3 a, ::Vector3 b, ::Vector3 c) const;
        [[nodiscard]] Vector3 unproject(const Matrix& projection, const Matrix& view) const;
        [[nodiscard]] Vector3 rotate(Quaternion quaternion) const;
        [[nodiscard]] Vector3 rotate(::Vector3 axis, float angle) const;
        [[nodiscard]] Vector3 moveTowards(::Vector3 target, float maxDistance) const;
        [[nodiscard]] Vector3 invert() const;
        [[nodiscard]] Vector3 clamp(::Vector3 min, ::Vector3 max) const;
        [[nodiscard]] Vector3 clamp(float min, float max) const;
        [[nodiscard]] bool equals(::Vector3 vec) const;
        [[nodiscard]] Vector3 refract(::Vector3 n, float r) const;

        Vector3& operator=(const ::Vector3& vec);
        bool operator==(const ::Vector3& vec) const;
        bool operator!=(const ::Vector3& vec) const;

        Vector3 operator+(const ::Vector3& Vector3) const;
        Vector3 operator+(float num) const;

        Vector3 operator+=(const ::Vector3& Vector3);
        Vector3 operator+=(float num);

        Vector3 operator-(const ::Vector3& Vector3) const;
        Vector3 operator-(float num) const;

        Vector3 operator-=(const ::Vector3& Vector3);
        Vector3 operator-=(float num);

        Vector3 operator*(const ::Vector3& Vector3) const;
        Vector3 operator*(float num) const;

        Vector3 operator*=(const ::Vector3& Vector3);
        Vector3 operator*=(float num);

        Vector3 operator/(const ::Vector3& Vector3) const;
        Vector3 operator/(float num) const;

        Vector3 operator/=(const ::Vector3& Vector3);
        Vector3 operator/=(float num);

        Vector3 operator%(const ::Vector3& Vector3) const;
        Vector3 operator%(float num) const;

        Vector3 operator%=(const ::Vector3& Vector3);
        Vector3 operator%=(float num);

        explicit operator float3() const;
        explicit operator float*() const;

        static Vector3 zero();
        static Vector3 one();
    };
}
