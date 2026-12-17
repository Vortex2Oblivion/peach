#include "peach/math/Vector3.hpp"

#include "raymath.h"

namespace peach::math
{
    Vector3::Vector3(const float x, const float y, const float z) : ::Vector3{.x = x, .y = y, .z = z}
    {
    }

    Vector3::Vector3(const ::Vector3 vec) : Vector3(vec.x, vec.y)
    {
    }

    Vector3::~Vector3() = default;

    void Vector3::set(const float x, const float y)
    {
        this->x = x;
        this->y = y;
    }

    float Vector3::length() const
    {
        return Vector3Length(*this);
    }

    float Vector3::lengthSquared() const
    {
        return Vector3LengthSqr(*this);
    }

    float Vector3::dotProduct(const ::Vector3 vec) const
    {
        return Vector3DotProduct(*this, vec);
    }

    Vector3 Vector3::crossProduct(const ::Vector3 vec) const
    {
        return Vector3(Vector3CrossProduct(*this, vec));
    }

    Vector3 Vector3::perpendicular() const
    {
        return Vector3(Vector3Perpendicular(*this));
    }

    float Vector3::distance(const ::Vector3 vec) const
    {
        return Vector3Distance(*this, vec);
    }

    float Vector3::distanceSquared(const ::Vector3 vec) const
    {
        return Vector3DistanceSqr(*this, vec);
    }

    float Vector3::angle(const ::Vector3 vec) const
    {
        return Vector3Angle(*this, vec);
    }

    Vector3 Vector3::normalize() const
    {
        return Vector3(Vector3Normalize(*this));
    }

    Vector3 Vector3::project(const ::Vector3 vec) const
    {
        return Vector3(Vector3Project(*this, vec));
    }

    Vector3 Vector3::reject(const ::Vector3 vec) const
    {
        return Vector3(Vector3Reject(*this, vec));
    }

    void Vector3::orthoNormalize(::Vector3* vec)
    {
        Vector3OrthoNormalize(this, vec);
    }

    Vector3 Vector3::transform(const Matrix& mat) const
    {
        return Vector3(Vector3Transform(*this, mat));
    }

    Vector3 Vector3::lerp(const ::Vector3 vec, const float amount) const
    {
        return Vector3(Vector3Lerp(*this, vec, amount));
    }

    Vector3 Vector3::cubicHermite(const ::Vector3 tangent1, const ::Vector3 v2, const ::Vector3 tangent2,
                                  const float amount) const
    {
        return Vector3(Vector3CubicHermite(*this, tangent1, v2, tangent2, amount));
    }

    Vector3 Vector3::reflect(const ::Vector3 normal) const
    {
        return Vector3(Vector3Reflect(*this, normal));
    }

    Vector3 Vector3::min(const ::Vector3 vec) const
    {
        return Vector3(Vector3Min(*this, vec));
    }

    Vector3 Vector3::max(const ::Vector3 vec) const
    {
        return Vector3(Vector3Max(*this, vec));
    }

    Vector3 Vector3::barycenter(const ::Vector3 a, const ::Vector3 b, const ::Vector3 c) const
    {
        return Vector3(Vector3Barycenter(*this, a, b, c));
    }

    Vector3 Vector3::unproject(const Matrix& projection, const Matrix& view) const
    {
        return Vector3(Vector3Unproject(*this, projection, view));
    }

    Vector3 Vector3::rotate(const Quaternion quaternion) const
    {
        return Vector3(Vector3RotateByQuaternion(*this, quaternion));
    }

    Vector3 Vector3::rotate(const ::Vector3 axis, const float angle) const
    {
        return Vector3(Vector3RotateByAxisAngle(*this, axis, angle));
    }

    Vector3 Vector3::moveTowards(const ::Vector3 target, const float maxDistance) const
    {
        return Vector3(Vector3MoveTowards(*this, target, maxDistance));
    }

    Vector3 Vector3::invert() const
    {
        return Vector3(Vector3Invert(*this));
    }

    Vector3 Vector3::clamp(const ::Vector3 min, const ::Vector3 max) const
    {
        return Vector3(Vector3Clamp(*this, min, max));
    }

    Vector3 Vector3::clamp(const float min, const float max) const
    {
        return Vector3(Vector3ClampValue(*this, min, max));
    }

    bool Vector3::equals(const ::Vector3 vec) const
    {
        return Vector3Equals(*this, vec);
    }

    Vector3 Vector3::refract(const ::Vector3 n, const float r) const
    {
        return Vector3(Vector3Refract(*this, n, r));
    }

    Vector3& Vector3::operator=(const ::Vector3& vec)
    {
        set(vec.x, vec.y);
        return *this;
    }

    bool Vector3::operator==(const ::Vector3& vec) const
    {
        return Vector3Equals(*this, vec);
    }

    bool Vector3::operator!=(const ::Vector3& vec) const
    {
        return !Vector3Equals(*this, vec);
    }

    Vector3 Vector3::operator+(const ::Vector3& vec) const
    {
        return Vector3(Vector3Add(*this, vec));
    }

    Vector3 Vector3::operator+(const float num) const
    {
        return Vector3(Vector3AddValue(*this, num));
    }

    Vector3 Vector3::operator+=(const ::Vector3& Vector3)
    {
        set(this->x + Vector3.x, this->y + Vector3.y);
        return *this;
    }

    Vector3 Vector3::operator+=(const float num)
    {
        set(this->x + num, this->y + num);
        return *this;
    }

    Vector3 Vector3::operator-(const ::Vector3& vec) const
    {
        return Vector3(Vector3Subtract(*this, vec));
    }

    Vector3 Vector3::operator-(const float num) const
    {
        return Vector3(Vector3SubtractValue(*this, num));
    }

    Vector3 Vector3::operator-=(const ::Vector3& Vector3)
    {
        set(this->x - Vector3.x, this->y - Vector3.y);
        return *this;
    }

    Vector3 Vector3::operator-=(const float num)
    {
        set(this->x - num, this->y - num);
        return *this;
    }

    Vector3 Vector3::operator*(const ::Vector3& vec) const
    {
        return Vector3(Vector3Multiply(*this, vec));
    }

    Vector3 Vector3::operator*(const float num) const
    {
        return Vector3(Vector3Scale(*this, num));
    }


    Vector3 Vector3::operator*=(const ::Vector3& Vector3)
    {
        set(this->x * Vector3.x, this->y * Vector3.y);
        return *this;
    }

    Vector3 Vector3::operator*=(const float num)
    {
        set(this->x * num, this->y * num);
        return *this;
    }


    Vector3 Vector3::operator/(const ::Vector3& vec) const
    {
        return Vector3(Vector3Divide(*this, vec));
    }


    Vector3 Vector3::operator/(const float num) const
    {
        return Vector3(Vector3Scale(*this, 1.0f / num));
    }

    Vector3 Vector3::operator/=(const ::Vector3& Vector3)
    {
        set(this->x / Vector3.x, this->y / Vector3.y);
        return *this;
    }

    Vector3 Vector3::operator/=(const float num)
    {
        set(this->x / num, this->y / num);
        return *this;
    }

    Vector3 Vector3::operator%(const ::Vector3& vec) const
    {
        return Vector3(fmod(this->x, vec.x), fmod(this->y, vec.y));
    }

    Vector3 Vector3::operator%(const float num) const
    {
        return Vector3(fmod(this->x, num), fmod(this->y, num));
    }

    Vector3 Vector3::operator%=(const ::Vector3& Vector3)
    {
        set(fmod(this->x, Vector3.x), fmod(this->y, Vector3.y));
        return *this;
    }

    Vector3 Vector3::operator%=(const float num)
    {
        set(fmod(this->x, num), fmod(this->y, num));
        return *this;
    }

    Vector3::operator float3() const
    {
        return Vector3ToFloatV(*this);
    }

    Vector3::operator float*() const
    {
        return Vector3ToFloat(*this);
    }

    Vector3 Vector3::zero()
    {
        return Vector3(0.0f, 0.0f);
    }

    Vector3 Vector3::one()
    {
        return Vector3(1.0f, 1.0f);
    }
}
