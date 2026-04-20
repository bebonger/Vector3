#pragma once
#include <iostream>
#include <cmath>
#include <algorithm>

class alignas(16) Vector3 {
public:
    float x = 0.0f, y = 0.0f, z = 0.0f;

    static constexpr float EPSILON = 1e-6f;

    Vector3() = default;
    constexpr Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

    // Math

    [[nodiscard]] constexpr float dot(const Vector3& b) const noexcept { return x * b.x + y * b.y + z * b.z; }
    [[nodiscard]] constexpr Vector3 cross(const Vector3& b) const noexcept { return { y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x }; }
    [[nodiscard]] constexpr float lengthSquared() const noexcept { return x * x + y * y + z * z; }
    [[nodiscard]] float length() const noexcept { return std::sqrt(lengthSquared()); }
    
    // Creates new normalized Vector3
    [[nodiscard]] Vector3 normalized() const noexcept {
        float lenSq = lengthSquared();
        return (lenSq < EPSILON) ? Vector3{0,0,0} : *this * (1.0f / std::sqrt(lenSq));
    }

    // Normalizes the original vector
    void normalize() noexcept {
        float lenSq = lengthSquared();
        if (lenSq > EPSILON) {
            float invLen = 1.0f / std::sqrt(lenSq);
            x *= invLen; y *= invLen; z *= invLen;
        }
    }

    // Unary Operators

    [[nodiscard]] constexpr Vector3 operator-() const noexcept { return {-x, -y, -z}; }

    // Binary Operators (Arithmetic)

    [[nodiscard]] constexpr Vector3 operator+(const Vector3& b) const noexcept { return {x + b.x, y + b.y, z + b.z}; }
    [[nodiscard]] constexpr Vector3 operator-(const Vector3& b) const noexcept { return {x - b.x, y - b.y, z - b.z}; }
    [[nodiscard]] constexpr Vector3 operator*(float s) const noexcept { return {x * s, y * s, z * s}; }
    [[nodiscard]] constexpr Vector3 operator/(float s) const noexcept { 
        float inv = (std::abs(s) < EPSILON) ? 0.0f : 1.0f / s;
        return {x * inv, y * inv, z * inv};
    }
    [[nodiscard]] friend constexpr Vector3 operator*(float s, const Vector3& v) noexcept { return v * s; }

    // Assignment Operators

    constexpr Vector3& operator+=(const Vector3& b) noexcept { x += b.x; y += b.y; z += b.z; return *this; }
    constexpr Vector3& operator-=(const Vector3& b) noexcept { x -= b.x; y -= b.y; z -= b.z; return *this; }
    constexpr Vector3& operator*=(float s) noexcept { x *= s; y *= s; z *= s; return *this; }
    constexpr Vector3& operator/=(float s) noexcept {
        float inv = (std::abs(s) < EPSILON) ? 0.0f : 1.0f / s;
        x *= inv; y *= inv; z *= inv;
        return *this;
    }

    // Comparison

    [[nodiscard]] bool isZero() const noexcept { return lengthSquared() < EPSILON; }
    [[nodiscard]] bool operator==(const Vector3& b) const noexcept { return (*this - b).isZero(); }
    [[nodiscard]] bool operator!=(const Vector3& b) const noexcept { return !(*this == b); }

    // Access

    [[nodiscard]] constexpr float& operator[](int i) { return (i == 0) ? x : (i == 1) ? y : z; } // Allow modification via index: v[0] = 10.0f;
    [[nodiscard]] constexpr float operator[](int i) const { return (i == 0) ? x : (i == 1) ? y : z; } // read-only access
    friend std::ostream& operator<<(std::ostream& os, const Vector3& v) { return os << "[" << v.x << ", " << v.y << ", " << v.z << "]"; }

    // Physics Utilities

    [[nodiscard]] constexpr Vector3 project(const Vector3& onto) const noexcept {
        float d = onto.lengthSquared();
        return (d < EPSILON) ? Vector3{0,0,0} : onto * (this->dot(onto) / d);
    }

    [[nodiscard]] constexpr Vector3 reflect(const Vector3& normal) const noexcept {
        return *this - (normal * (2.0f * this->dot(normal))); 
    }

    [[nodiscard]] static constexpr Vector3 lerp(const Vector3& a, const Vector3& b, float t) noexcept {
        t = (t < 0.0f) ? 0.0f : (t > 1.0f) ? 1.0f : t;
        return a + (b - a) * t;
    }
};