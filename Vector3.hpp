#pragma once
#include <iostream>
#include <cmath>
#include <algorithm>
#include <cassert>

class alignas(16) Vector3 {
public:
    float x = 0.0f, y = 0.0f, z = 0.0f;

private:
    float _pad = 0.0f; // SIMD padding - keeps struct at 16 bytes (4 floats). Do not use directly.

public:
    static constexpr float EPSILON = 1e-6f;

    // === Constructors ===

    Vector3() = default;
    constexpr Vector3(float x, float y, float z) : x(x), y(y), z(z), _pad(0.0f) {}

    // === Math ===

    [[nodiscard]] constexpr float dot(const Vector3& b) const noexcept { return x * b.x + y * b.y + z * b.z; }
    [[nodiscard]] constexpr Vector3 cross(const Vector3& b) const noexcept { return { y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x }; }
    [[nodiscard]] constexpr float lengthSquared() const noexcept { return x * x + y * y + z * z; }
    [[nodiscard]] float length() const noexcept { return std::sqrt(lengthSquared()); }

    // Creates a new normalized Vector3
    [[nodiscard]] Vector3 normalized() const noexcept {
        Vector3 v = *this;
        v.normalize();
        return v;
    }

    // Normalizes the original vector in-place
    void normalize() noexcept {
        float lenSq = lengthSquared();
        if (lenSq < EPSILON) {
            x = y = z = 0.0f; // Reset to zero if too small
        } else {
            float invLen = 1.0f / std::sqrt(lenSq);
            x *= invLen; y *= invLen; z *= invLen;
        }
    }

    // Distance between two points
    [[nodiscard]] static float distance(const Vector3& a, const Vector3& b) noexcept {
        return (a - b).length();
    }

    // Squared distance — avoids sqrt, prefer this for comparisons
    [[nodiscard]] static constexpr float distanceSquared(const Vector3& a, const Vector3& b) noexcept {
        return (a - b).lengthSquared();
    }

    // Angle in radians between two vectors (both must be non-zero)
    [[nodiscard]] static float angle(const Vector3& a, const Vector3& b) noexcept {
        float lenProduct = a.length() * b.length();
        if (lenProduct < EPSILON) return 0.0f;
        float cosTheta = a.dot(b) / lenProduct;
        // Clamp to [-1, 1] to guard against float imprecision going slightly out of acos domain
        cosTheta = (cosTheta < -1.0f) ? -1.0f : (cosTheta > 1.0f) ? 1.0f : cosTheta;
        return std::acos(cosTheta);
    }

    // Projection onto another vector
    [[nodiscard]] constexpr Vector3 project(const Vector3& onto) const noexcept {
        float d = onto.lengthSquared();
        return (d < EPSILON) ? Vector3{0,0,0} : onto * (this->dot(onto) / d);
    }

    // Reflection along another vector
    [[nodiscard]] constexpr Vector3 reflect(const Vector3& normal) const noexcept {
        return *this - (normal * (2.0f * this->dot(normal)));
    }

    // Linear interpolation between a and b vectors
    // Returns a vector in-between given t
    [[nodiscard]] static constexpr Vector3 lerp(const Vector3& a, const Vector3& b, float t) noexcept {
        t = (t < 0.0f) ? 0.0f : (t > 1.0f) ? 1.0f : t;
        return a + (b - a) * t;
    }

    // Spherical linear interpolation — unlike lerp, preserves direction magnitude
    // and travels along the great-circle arc between a and b. t is clamped to [0, 1].
    // Falls back to lerp if vectors are nearly parallel or anti-parallel.
    [[nodiscard]] static Vector3 slerp(const Vector3& a, const Vector3& b, float t) noexcept {
        t = (t < 0.0f) ? 0.0f : (t > 1.0f) ? 1.0f : t;

        float dot = a.normalized().dot(b.normalized());
        dot = (dot < -1.0f) ? -1.0f : (dot > 1.0f) ? 1.0f : dot;

        // If nearly parallel, fall back to lerp to avoid sin(~0) instability
        if (dot > 1.0f - EPSILON)
            return lerp(a, b, t).normalized() * (a.length() + (b.length() - a.length()) * t);

        float theta = std::acos(dot);
        float sinTheta = std::sin(theta);
        float wa = std::sin((1.0f - t) * theta) / sinTheta;
        float wb = std::sin(t * theta) / sinTheta;

        float lenA = a.length(), lenB = b.length();
        float interpLen = lenA + (lenB - lenA) * t;

        return (a.normalized() * wa + b.normalized() * wb) * interpLen;
    }

    // Per-component absolute value
    [[nodiscard]] constexpr Vector3 abs() const noexcept {
        return { x < 0.0f ? -x : x,
                 y < 0.0f ? -y : y,
                 z < 0.0f ? -z : z };
    }

    // Per-component min of two vectors — useful for AABB construction
    [[nodiscard]] static constexpr Vector3 min(const Vector3& a, const Vector3& b) noexcept {
        return { a.x < b.x ? a.x : b.x,
                 a.y < b.y ? a.y : b.y,
                 a.z < b.z ? a.z : b.z };
    }

    // Per-component max of two vectors — useful for AABB construction
    [[nodiscard]] static constexpr Vector3 max(const Vector3& a, const Vector3& b) noexcept {
        return { a.x > b.x ? a.x : b.x,
                 a.y > b.y ? a.y : b.y,
                 a.z > b.z ? a.z : b.z };
    }

    // Per-component clamp between lo and hi vectors
    [[nodiscard]] static constexpr Vector3 clamp(const Vector3& v, const Vector3& lo, const Vector3& hi) noexcept {
        return min(max(v, lo), hi);
    }

    // === Unary Operators ===

    [[nodiscard]] constexpr Vector3 operator-() const noexcept { return {-x, -y, -z}; }

    // === Binary Operators (Arithmetic) ===

    [[nodiscard]] constexpr Vector3 operator+(const Vector3& b) const noexcept { return {x + b.x, y + b.y, z + b.z}; }
    [[nodiscard]] constexpr Vector3 operator-(const Vector3& b) const noexcept { return {x - b.x, y - b.y, z - b.z}; }
    [[nodiscard]] constexpr Vector3 operator*(float s) const noexcept { return {x * s, y * s, z * s}; }

    [[nodiscard]] constexpr Vector3 operator/(float s) const noexcept {
#ifdef _DEBUG
        assert(std::abs(s) >= EPSILON && "Vector3: division by zero");
#endif
        float inv = (std::abs(s) < EPSILON) ? 0.0f : 1.0f / s;
        return {x * inv, y * inv, z * inv};
    }

    [[nodiscard]] friend constexpr Vector3 operator*(float s, const Vector3& v) noexcept { return v * s; }

    // === Assignment Operators ===

    constexpr Vector3& operator+=(const Vector3& b) noexcept { x += b.x; y += b.y; z += b.z; return *this; }
    constexpr Vector3& operator-=(const Vector3& b) noexcept { x -= b.x; y -= b.y; z -= b.z; return *this; }
    constexpr Vector3& operator*=(float s) noexcept { x *= s; y *= s; z *= s; return *this; }

    constexpr Vector3& operator/=(float s) noexcept {
#ifdef _DEBUG
        assert(std::abs(s) >= EPSILON && "Vector3: division by zero");
#endif
        float inv = (std::abs(s) < EPSILON) ? 0.0f : 1.0f / s;
        x *= inv; y *= inv; z *= inv;
        return *this;
    }

    // === Comparison ===

    [[nodiscard]] bool isZero() const noexcept { return lengthSquared() < EPSILON; }

    // Explicit epsilon equality — use this instead of operator== in physics code
    // where world-scale varies. Pass an epsilon appropriate for your simulation scale.
    [[nodiscard]] bool epsilonEqual(const Vector3& b, float eps) const noexcept {
        return (*this - b).lengthSquared() < eps * eps;
    }

    // operator== uses the class EPSILON — fine for unit-scale, but see epsilonEqual() for physics
    [[nodiscard]] bool operator==(const Vector3& b) const noexcept { return epsilonEqual(b, EPSILON); }
    [[nodiscard]] bool operator!=(const Vector3& b) const noexcept { return !(*this == b); }

    // === Access ===

    [[nodiscard]] constexpr float& operator[](int i) { return (i == 0) ? x : (i == 1) ? y : z; }
    [[nodiscard]] constexpr float  operator[](int i) const { return (i == 0) ? x : (i == 1) ? y : z; }
    friend std::ostream& operator<<(std::ostream& os, const Vector3& v) { return os << "[" << v.x << ", " << v.y << ", " << v.z << "]"; }
};