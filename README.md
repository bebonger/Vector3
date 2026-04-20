# Vector3

> 📌 **This project was built for practice** — to explore C++17 features, SIMD-aware design, and physics math. It is not intended for production use, but may serve as a solid reference or starting point.

A lightweight, header-only 3D vector class for C++17 and above. Covers the math needed for game engines, physics simulations, and graphics applications — with a focus on correctness, zero-division safety, and compile-time evaluation where possible.

---

## Features

- **Header-only** — drop `Vector3.hpp` in and go
- **16-byte aligned** with explicit `float _pad` for safe SIMD memory layout
- **`constexpr`** throughout for compile-time math where possible
- **Zero-division safety** in `/` and `/=` — returns zero vector in release, asserts in debug
- **Scale-aware equality** via `epsilonEqual(v, eps)` alongside `operator==`
- **Full physics math** — projection, reflection, lerp, slerp, angle, distance, per-component ops
- **`[[nodiscard]]`** on all math methods to prevent silent result discards

---

## Requirements

- C++17 or later
- Standard library headers: `<cmath>`, `<algorithm>`, `<iostream>`, `<cassert>`

---

## Installation

Copy `Vector3.hpp` into your project and include it:

```cpp
#include "Vector3.hpp"
```

No build system or dependencies required.

---

## Quick Start

```cpp
#include "Vector3.hpp"
#include <iostream>

int main() {
    Vector3 a(1.0f, 2.0f, 3.0f);
    Vector3 b(4.0f, 5.0f, 6.0f);

    std::cout << a + b << "\n";      // [5, 7, 9]
    std::cout << a.dot(b) << "\n";   // 32
    std::cout << a.cross(b) << "\n"; // [-3, 6, -3]
}
```

---

## API Reference

### Construction

```cpp
Vector3 a;                     // (0, 0, 0)
Vector3 b(1.0f, 2.0f, 3.0f); // explicit components
```

---

### Arithmetic Operators

```cpp
Vector3 a(1.0f, 0.0f, 0.0f);
Vector3 b(0.0f, 1.0f, 0.0f);

Vector3 c = a + b;      // [1, 1, 0]
Vector3 d = a - b;      // [1, -1, 0]
Vector3 e = -a;         // [-1, 0, 0]
Vector3 f = a * 3.0f;   // [3, 0, 0]
Vector3 g = a / 2.0f;   // [0.5, 0, 0]
Vector3 h = 5.0f * a;   // [5, 0, 0]  (scalar-on-left supported)

a += b;   a -= b;   a *= 2.0f;   a /= 2.0f;
```

Division by values within `EPSILON` (`1e-6f`) returns a zero vector in release builds and triggers an `assert` in debug builds (`_DEBUG` defined).

---

### Magnitude & Normalization

```cpp
Vector3 v(3.0f, 4.0f, 0.0f);

float lenSq = v.lengthSquared(); // 25 — no sqrt, fast for comparisons
float len   = v.length();        // 5

Vector3 unit = v.normalized();   // [0.6, 0.8, 0] — returns new vector
v.normalize();                   // mutates v in-place
```

---

### Dot & Cross Product

```cpp
Vector3 a(1.0f, 0.0f, 0.0f);
Vector3 b(0.0f, 1.0f, 0.0f);

float   d = a.dot(b);   // 0.0 — perpendicular
Vector3 c = a.cross(b); // [0, 0, 1] — right-hand rule
```

---

### Distance

```cpp
Vector3 a(0.0f, 0.0f, 0.0f);
Vector3 b(3.0f, 4.0f, 0.0f);

float d   = Vector3::distance(a, b);        // 5.0
float dSq = Vector3::distanceSquared(a, b); // 25.0 — avoids sqrt, prefer for comparisons
```

---

### Angle

Returns the angle in **radians** between two vectors. Safe against float imprecision at the `acos` domain boundary.

```cpp
Vector3 a(1.0f, 0.0f, 0.0f);
Vector3 b(0.0f, 1.0f, 0.0f);

float rad = Vector3::angle(a, b); // 1.5708 (~π/2)
```

---

### Per-Component Operations

```cpp
Vector3 v(-1.0f, 2.0f, -3.0f);
Vector3 absV = v.abs(); // [1, 2, 3]

Vector3 a(1.0f, 4.0f, 2.0f);
Vector3 b(3.0f, 1.0f, 5.0f);

Vector3 lo = Vector3::min(a, b);              // [1, 1, 2]
Vector3 hi = Vector3::max(a, b);              // [3, 4, 5]
Vector3 clamped = Vector3::clamp(v, lo, hi);  // per-component clamp
```

`min` and `max` are especially useful for building AABBs in collision detection.

---

### Comparison & Equality

```cpp
Vector3 a(1.0f, 0.0f, 0.0f);

bool zero  = a.isZero();    // false
bool equal = (a == a);      // true — uses EPSILON internally

// For physics code where world scale varies, pass your own epsilon:
bool nearlyEqual = a.epsilonEqual(a, 1e-4f);
```

`operator==` is convenient for unit-scale work. In a physics engine where positions might be in the hundreds or thousands, prefer `epsilonEqual` with a scale-appropriate threshold.

---

### Physics Utilities

#### Project

Returns the component of a vector along another vector.

```cpp
Vector3 velocity(3.0f, 4.0f, 0.0f);
Vector3 axis(1.0f, 0.0f, 0.0f);

Vector3 along = velocity.project(axis); // [3, 0, 0]
```

#### Reflect

Reflects a vector about a surface normal. The normal should be unit length for a correct result.

```cpp
Vector3 ray(1.0f, -1.0f, 0.0f);
Vector3 normal(0.0f, 1.0f, 0.0f);

Vector3 bounced = ray.reflect(normal); // [1, 1, 0]
```

#### Lerp

Linear interpolation between two vectors. `t` is clamped to `[0, 1]`.

```cpp
Vector3 a(0.0f, 0.0f, 0.0f);
Vector3 b(10.0f, 10.0f, 0.0f);

Vector3 mid = Vector3::lerp(a, b, 0.5f); // [5, 5, 0]
```

#### Slerp

Spherical linear interpolation — travels along the great-circle arc between two directions while also interpolating magnitude. More correct than `lerp` for direction and orientation blending. Falls back to `lerp` automatically when vectors are nearly parallel to avoid numerical instability.

```cpp
Vector3 a(1.0f, 0.0f, 0.0f);
Vector3 b(0.0f, 1.0f, 0.0f);

Vector3 mid = Vector3::slerp(a, b, 0.5f); // ~[0.707, 0.707, 0] — arc midpoint
```

---

### Component Access

```cpp
Vector3 v(1.0f, 2.0f, 3.0f);

float x = v.x;   // by name
float y = v[1];  // by index — read (0=x, 1=y, 2=z)
v[2] = 10.0f;    // by index — write

std::cout << v;  // [1, 2, 3]
```

---

## Design Notes

**SIMD alignment** — The class is `alignas(16)` with an explicit `float _pad` member, making the struct a clean 16 bytes. This avoids silent compiler padding, prevents surprises with `memcpy` and serialization, and makes future SSE/NEON intrinsic extensions straightforward.

**`lengthSquared` over `length`** — Prefer `lengthSquared()` and `distanceSquared()` for comparisons — they skip a `sqrt` and are meaningfully faster in tight loops.

**`normalized` vs `normalize`** — `normalized()` returns a new vector (functional style); `normalize()` mutates in-place. Pick whichever fits your data flow.

**Epsilon strategy** — `EPSILON = 1e-6f` is used internally for zero-checks in normalization, division, and `operator==`. This suits unit-scale simulations. For physics engines operating at varying world scales, use `epsilonEqual(v, eps)` with an appropriate threshold.

**Debug asserts** — Division by near-zero triggers `assert` when `_DEBUG` is defined, helping catch bugs early. In release builds it silently returns zero. If your toolchain uses `NDEBUG` instead, swap the `#ifdef` accordingly.

---

## License

This project is licensed under the MIT License — see the LICENSE file for details.