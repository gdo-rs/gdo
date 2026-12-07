#pragma once
#include <cmath>
#include <vector>
#include <array>

namespace gdo::common::math {

struct Vec2 { float x, y; };
struct Vec3 { float x, y, z; };
struct Vec4 { float x, y, z, w; };
struct Mat4 { std::array<float, 16> data; };

inline float dot(const Vec2& a, const Vec2& b) { return a.x*b.x + a.y*b.y; }
inline float dot(const Vec3& a, const Vec3& b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
inline float length(const Vec2& v) { return std::sqrt(v.x*v.x + v.y*v.y); }
inline float length(const Vec3& v) { return std::sqrt(v.x*v.x + v.y*v.y + v.z*v.z); }
inline Vec2 normalize(const Vec2& v) { float l = length(v); return {v.x/l, v.y/l}; }
inline Vec3 normalize(const Vec3& v) { float l = length(v); return {v.x/l, v.y/l, v.z/l}; }

// SIMD helpers
void simd_dot_product(const float* a, const float* b, size_t n, float* result);
void simd_normalize(float* v, size_t n);

} // namespace gdo::common::math
