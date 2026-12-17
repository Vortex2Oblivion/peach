#include "peach/math/Vector4.hpp"

#include "raymath.h"

namespace peach::math
{
    Vector4::Vector4(const float x, const float y, const float z, const float w) : ::Vector4{.x = x, .y = y, .z = z, .w = w}
    {
    }

    Vector4::Vector4(const ::Vector4 vec) : Vector4(vec.x, vec.y)
    {
    }

    Vector4::~Vector4() = default;

    void Vector4::set(const float x, const float y)
    {
        this->x = x;
        this->y = y;
    }

    float Vector4::length() const
    {
        return Vector4Length(*this);
    }

    float Vector4::lengthSquared() const
    {
        return Vector4LengthSqr(*this);
    }

    float Vector4::dotProduct(const ::Vector4 vec) const
    {
        return Vector4DotProduct(*this, vec);
    }

    float Vector4::distance(const ::Vector4 vec) const
    {
        return Vector4Distance(*this, vec);
    }

    float Vector4::distanceSquared(const ::Vector4 vec) const
    {
        return Vector4DistanceSqr(*this, vec);
    }

    Vector4 Vector4::normalize() const
    {
        return Vector4(Vector4Normalize(*this));
    }

    Vector4 Vector4::lerp(const ::Vector4 vec, const float amount) const
    {
        return Vector4(Vector4Lerp(*this, vec, amount));
    }

    Vector4 Vector4::min(const ::Vector4 vec) const
    {
        return Vector4(Vector4Min(*this, vec));
    }

    Vector4 Vector4::max(const ::Vector4 vec) const
    {
        return Vector4(Vector4Max(*this, vec));
    }

    Vector4 Vector4::moveTowards(const ::Vector4 target, const float maxDistance) const
    {
        return Vector4(Vector4MoveTowards(*this, target, maxDistance));
    }

    Vector4 Vector4::invert() const
    {
        return Vector4(Vector4Invert(*this));
    }

    bool Vector4::equals(const ::Vector4 vec) const
    {
        return Vector4Equals(*this, vec);
    }

    Vector4& Vector4::operator=(const ::Vector4& vec)
    {
        set(vec.x, vec.y);
        return *this;
    }

    bool Vector4::operator==(const ::Vector4& vec) const
    {
        return Vector4Equals(*this, vec);
    }

    bool Vector4::operator!=(const ::Vector4& vec) const
    {
        return !Vector4Equals(*this, vec);
    }

    Vector4 Vector4::operator+(const ::Vector4& vec) const
    {
        return Vector4(Vector4Add(*this, vec));
    }

    Vector4 Vector4::operator+(const float num) const
    {
        return Vector4(Vector4AddValue(*this, num));
    }

    Vector4 Vector4::operator+=(const ::Vector4& Vector4)
    {
        set(this->x + Vector4.x, this->y + Vector4.y);
        return *this;
    }

    Vector4 Vector4::operator+=(const float num)
    {
        set(this->x + num, this->y + num);
        return *this;
    }

    Vector4 Vector4::operator-(const ::Vector4& vec) const
    {
        return Vector4(Vector4Subtract(*this, vec));
    }

    Vector4 Vector4::operator-(const float num) const
    {
        return Vector4(Vector4SubtractValue(*this, num));
    }

    Vector4 Vector4::operator-=(const ::Vector4& Vector4)
    {
        set(this->x - Vector4.x, this->y - Vector4.y);
        return *this;
    }

    Vector4 Vector4::operator-=(const float num)
    {
        set(this->x - num, this->y - num);
        return *this;
    }

    Vector4 Vector4::operator*(const ::Vector4& vec) const
    {
        return Vector4(Vector4Multiply(*this, vec));
    }

    Vector4 Vector4::operator*(const float num) const
    {
        return Vector4(Vector4Scale(*this, num));
    }


    Vector4 Vector4::operator*=(const ::Vector4& Vector4)
    {
        set(this->x * Vector4.x, this->y * Vector4.y);
        return *this;
    }

    Vector4 Vector4::operator*=(const float num)
    {
        set(this->x * num, this->y * num);
        return *this;
    }


    Vector4 Vector4::operator/(const ::Vector4& vec) const
    {
        return Vector4(Vector4Divide(*this, vec));
    }


    Vector4 Vector4::operator/(const float num) const
    {
        return Vector4(Vector4Scale(*this, 1.0f / num));
    }

    Vector4 Vector4::operator/=(const ::Vector4& Vector4)
    {
        set(this->x / Vector4.x, this->y / Vector4.y);
        return *this;
    }

    Vector4 Vector4::operator/=(const float num)
    {
        set(this->x / num, this->y / num);
        return *this;
    }

    Vector4 Vector4::operator%(const ::Vector4& vec) const
    {
        return Vector4(fmod(this->x, vec.x), fmod(this->y, vec.y));
    }

    Vector4 Vector4::operator%(const float num) const
    {
        return Vector4(fmod(this->x, num), fmod(this->y, num));
    }

    Vector4 Vector4::operator%=(const ::Vector4& Vector4)
    {
        set(fmod(this->x, Vector4.x), fmod(this->y, Vector4.y));
        return *this;
    }

    Vector4 Vector4::operator%=(const float num)
    {
        set(fmod(this->x, num), fmod(this->y, num));
        return *this;
    }

    Vector4 Vector4::zero()
    {
        return Vector4(0.0f, 0.0f);
    }

    Vector4 Vector4::one()
    {
        return Vector4(1.0f, 1.0f);
    }
}
