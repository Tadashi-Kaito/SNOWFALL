#pragma once
#include <cmath>
namespace snowfall {
struct Vec3 {
 float x{0}, y{0}, z{0};
 Vec3 operator+(const Vec3& v) const { return {x+v.x,y+v.y,z+v.z}; }
 Vec3 operator-(const Vec3& v) const { return {x-v.x,y-v.y,z-v.z}; }
 Vec3 operator*(float s) const { return {x*s,y*s,z*s}; }
 Vec3& operator+=(const Vec3& v) { x+=v.x; y+=v.y; z+=v.z; return *this; }
};
inline float lengthSquared(const Vec3& v) { return v.x*v.x+v.y*v.y+v.z*v.z; }
inline float length(const Vec3& v) { return std::sqrt(lengthSquared(v)); }
}