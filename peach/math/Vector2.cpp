#include "peach/math/Vector2.hpp"

#include "raymath.h"

namespace peach::math
{
    Vector2::Vector2(const float x, const float y) : ::Vector2{.x = x, .y = y}
    {
    }

    Vector2::Vector2(const ::Vector2 vec) : Vector2(vec.x, vec.y)
    {
    }

    Vector2::~Vector2() = default;

    void Vector2::set(const float x, const float y)
    {
        this->x = x;
        this->y = y;
    }

    float Vector2::length() const
    {
        return Vector2Length(*this);
    }

    float Vector2::lengthSquared() const
    {
        return Vector2LengthSqr(*this);
    }

    float Vector2::dotProduct(const ::Vector2 vec) const
    {
        return Vector2DotProduct(*this, vec);
    }

    float Vector2::crossProduct(const ::Vector2 vec) const
    {
        return Vector2CrossProduct(*this, vec);
    }

    float Vector2::distance(const ::Vector2 vec) const
    {
        return Vector2Distance(*this, vec);
    }

    float Vector2::distanceSquared(const ::Vector2 vec) const
    {
        return Vector2DistanceSqr(*this, vec);
    }

    float Vector2::angle(const ::Vector2 vec) const
    {
        return Vector2Angle(*this, vec);
    }

    float Vector2::lineAngle(const ::Vector2 vec) const
    {
        return Vector2LineAngle(*this, vec);
    }

    math::Vector2 Vector2::normalize() const
    {
        return Vector2(Vector2Normalize(*this));
    }

    math::Vector2 Vector2::transform(const Matrix& mat) const
    {
        return Vector2(Vector2Transform(*this, mat));
    }

    math::Vector2 Vector2::lerp(const ::Vector2 vec, const float amount) const
    {
        return Vector2(Vector2Lerp(*this, vec, amount));
    }

    math::Vector2 Vector2::reflect(const ::Vector2 normal) const
    {
        return Vector2(Vector2Reflect(*this, normal));
    }

    math::Vector2 Vector2::min(const ::Vector2 vec) const
    {
        return Vector2(Vector2Min(*this, vec));
    }

    math::Vector2 Vector2::max(const ::Vector2 vec) const
    {
        return Vector2(Vector2Max(*this, vec));
    }

    math::Vector2 Vector2::rotate(const float radians) const
    {
        return Vector2(Vector2Rotate(*this, radians));
    }

    math::Vector2 Vector2::moveTowards(const ::Vector2 target, const float maxDistance) const
    {
        return Vector2(Vector2MoveTowards(*this, target, maxDistance));
    }

    math::Vector2 Vector2::invert() const
    {
        return Vector2(Vector2Invert(*this));
    }

    math::Vector2 Vector2::clamp(const ::Vector2 min, const ::Vector2 max) const
    {
        return Vector2(Vector2Clamp(*this, min, max));
    }

    math::Vector2 Vector2::clamp(const float min, const float max) const
    {
        return Vector2(Vector2ClampValue(*this, min, max));
    }

    bool Vector2::equals(const ::Vector2 vec) const
    {
        return Vector2Equals(*this, vec);
    }

    math::Vector2 Vector2::refract(const ::Vector2 n, const float r) const
    {
        return Vector2(Vector2Refract(*this, n, r));
    }

    Vector2& Vector2::operator=(const ::Vector2& vec)
    {
        set(vec.x, vec.y);
        return *this;
    }

    bool Vector2::operator==(const ::Vector2& vec) const
    {
        return Vector2Equals(*this, vec);
    }

    bool Vector2::operator!=(const ::Vector2& vec) const
    {
        return !Vector2Equals(*this, vec);
    }

    math::Vector2 Vector2::operator+(const ::Vector2& vec) const
    {
        return Vector2(Vector2Add(*this, vec));
    }

    math::Vector2 Vector2::operator+(const float num) const
    {
        return Vector2(Vector2AddValue(*this, num));
    }

    math::Vector2 Vector2::operator+=(const ::Vector2& vector2)
    {
        set(this->x + vector2.x, this->y + vector2.y);
        return *this;
    }

    math::Vector2 Vector2::operator+=(const float num)
    {
        set(this->x + num, this->y + num);
        return *this;
    }

    math::Vector2 Vector2::operator-(const ::Vector2& vec) const
    {
        return Vector2(Vector2Subtract(*this, vec));
    }

    math::Vector2 Vector2::operator-(const float num) const
    {
        return Vector2(Vector2SubtractValue(*this, num));
    }

    math::Vector2 Vector2::operator-=(const ::Vector2& vector2)
    {
        set(this->x - vector2.x, this->y - vector2.y);
        return *this;
    }

    math::Vector2 Vector2::operator-=(const float num)
    {
        set(this->x - num, this->y - num);
        return *this;
    }

    math::Vector2 Vector2::operator*(const ::Vector2& vec) const
    {
        return Vector2(Vector2Multiply(*this, vec));
    }

    math::Vector2 Vector2::operator*(const float num) const
    {
        return Vector2(Vector2Scale(*this, num));
    }


    math::Vector2 Vector2::operator*=(const ::Vector2& vector2)
    {
        set(this->x * vector2.x, this->y * vector2.y);
        return *this;
    }

    math::Vector2 Vector2::operator*=(const float num)
    {
        set(this->x * num, this->y * num);
        return *this;
    }


    math::Vector2 Vector2::operator/(const ::Vector2& vec) const
    {
        return Vector2(Vector2Divide(*this, vec));
    }


    math::Vector2 Vector2::operator/(const float num) const
    {
        return Vector2(Vector2Scale(*this, 1.0f / num));
    }

    math::Vector2 Vector2::operator/=(const ::Vector2& vector2)
    {
        set(this->x / vector2.x, this->y / vector2.y);
        return *this;
    }

    math::Vector2 Vector2::operator/=(const float num)
    {
        set(this->x / num, this->y / num);
        return *this;
    }

    math::Vector2 Vector2::operator%(const ::Vector2& vec) const
    {
        return Vector2(fmod(this->x, vec.x), fmod(this->y, vec.y));
    }

    math::Vector2 Vector2::operator%(const float num) const
    {
        return Vector2(fmod(this->x, num), fmod(this->y, num));
    }

    math::Vector2 Vector2::operator%=(const ::Vector2& vector2)
    {
        set(fmod(this->x, vector2.x), fmod(this->y, vector2.y));
        return *this;
    }

    math::Vector2 Vector2::operator%=(const float num)
    {
        set(fmod(this->x, num), fmod(this->y, num));
        return *this;
    }


    math::Vector2 Vector2::zero()
    {
        return Vector2(0.0f, 0.0f);
    }

    math::Vector2 Vector2::one()
    {
        return Vector2(1.0f, 1.0f);
    }
}
