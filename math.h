#pragma once
#include <cmath>
#include <cstdint>

struct V2 { float x, y; };
struct V3 { float x, y, z; };
struct M4 { float m[4][4]; };

inline V3 Sub(const V3& a, const V3& b) { return { a.x-b.x, a.y-b.y, a.z-b.z }; }
inline float Dot(const V3& a, const V3& b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
inline float Len(const V3& a) { return sqrtf(Dot(a,a)); }
inline float Dist(const V3& a, const V3& b) { return Len(Sub(a,b)); }

inline M4 Mul(const M4& a, const M4& b) {
    M4 r{};
    for (int i=0;i<4;i++) for (int j=0;j<4;j++) {
        float s=0; for (int k=0;k<4;k++) s += a.m[i][k]*b.m[k][j];
        r.m[i][j]=s;
    }
    return r;
}

inline bool WorldToScreen(const V3& w, const M4& vp, float sw, float sh, V2& out) {
    float x = vp.m[0][0]*w.x + vp.m[0][1]*w.y + vp.m[0][2]*w.z + vp.m[0][3];
    float y = vp.m[1][0]*w.x + vp.m[1][1]*w.y + vp.m[1][2]*w.z + vp.m[1][3];
    float z = vp.m[3][0]*w.x + vp.m[3][1]*w.y + vp.m[3][2]*w.z + vp.m[3][3];
    if (z <= 0.01f) return false;
    out.x = (sw * 0.5f) * (1.f + x / z);
    out.y = (sh * 0.5f) * (1.f - y / z);
    return true;
}