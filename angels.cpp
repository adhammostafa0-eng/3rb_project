#include <windows.h>
#include <cmath>
#include "sdk.h"
#include "config.h"

static volatile bool g_run = true;

struct Angles { float yaw, pitch; };

static Angles Toward(const V3& from, const V3& to) {
    float dx = to.x - from.x, dy = to.y - from.y, dz = to.z - from.z;
    float flat = sqrtf(dx * dx + dz * dz);
    Angles a{};
    a.yaw = atan2f(dx, dz) * 57.29578f;
    a.pitch = -atan2f(dy, flat) * 57.29578f;
    return a;
}

static const Entity* Select(const Scene& s, float sw, float sh) {
    float cx = sw * 0.5f, cy = sh * 0.5f, bestD = g_cfg.radius;
    const Entity* best = nullptr;
    for (const auto& e : s.entities) {
        if (!e.ok || e.range > g_cfg.assistRange) continue;
        V2 p{};
        if (!WorldToScreen(e.top, s.viewProj, sw, sh, p)) continue;
        float d = sqrtf((p.x-cx)*(p.x-cx) + (p.y-cy)*(p.y-cy));
        if (d < bestD) { bestD = d; best = &e; }
    }
    return best;
}

static void Snap(uint64_t self) {
    Scene s;
    if (!Capture(s)) return;
    const Entity* t = Select(s, (float)GetSystemMetrics(SM_CXSCREEN),
                                (float)GetSystemMetrics(SM_CYSCREEN));
    if (!t) return;
    Angles a = Toward(s.eye, t->top);
    if (g_cfg.flipYaw) a.yaw = -a.yaw;
    if (g_cfg.flipPitch) a.pitch = -a.pitch;
    float oy = g_mem.Read<float>(self + g_layout.yaw);
    float op = g_mem.Read<float>(self + g_layout.pitch);
    g_mem.Write<float>(self + g_layout.yaw, a.yaw);
    g_mem.Write<float>(self + g_layout.pitch, a.pitch);
    Sleep(g_cfg.hold);
    if (g_cfg.restore) {
        g_mem.Write<float>(self + g_layout.yaw, oy);
        g_mem.Write<float>(self + g_layout.pitch, op);
    }
}

static DWORD WINAPI Loop(LPVOID) {
    int lastShots = -1;
    while (g_run) {
        if (!g_cfg.angles || !g_layout.yaw) { Sleep(10); continue; }
        uint64_t base = g_mem.Base();
        if (!base) { Sleep(20); continue; }
        uint64_t self = Ptr(base + g_layout.localActor);
        if (!self) { Sleep(20); continue; }
        if (g_cfg.angleMode == 1) { Snap(self); Sleep(4); continue; }
        if (g_layout.shots) {
            int shots = g_mem.Read<int>(self + g_layout.shots);
            bool fired = lastShots >= 0 && shots < lastShots;
            lastShots = shots;
            if (fired) Snap(self);
        }
        Sleep(4);
    }
    return 0;
}

void AngleWriterStart() { CreateThread(nullptr, 0, Loop, nullptr, 0, nullptr); }
void AngleWriterStop() { g_run = false; }