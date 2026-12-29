#include <windows.h>
#include <cmath>
#include "sdk.h"
#include "config.h"

static void Nudge(float dx, float dy) {
    INPUT in{};
    in.type = INPUT_MOUSE;
    in.mi.dx = (LONG)dx; in.mi.dy = (LONG)dy;
    in.mi.dwFlags = MOUSEEVENTF_MOVE;
    SendInput(1, &in, sizeof(in));
}

void RunAssist(const Scene& s, float sw, float sh) {
    if (!g_cfg.assist) return;
    if (!(GetAsyncKeyState(g_cfg.assistKey) & 0x8000)) return;
    float cx = sw * 0.5f, cy = sh * 0.5f;
    const Entity* best = nullptr;
    float bestD = g_cfg.radius;
    for (const auto& e : s.entities) {
        if (!e.ok || e.range > g_cfg.assistRange) continue;
        V2 p{};
        if (!WorldToScreen(e.top, s.viewProj, sw, sh, p)) continue;
        float d = sqrtf((p.x-cx)*(p.x-cx) + (p.y-cy)*(p.y-cy));
        if (d < bestD) { bestD = d; best = &e; }
    }
    if (!best) return;
    V2 p{};
    if (!WorldToScreen(best->top, s.viewProj, sw, sh, p)) return;
    float dx = (p.x - cx) / g_cfg.smoothing;
    float dy = (p.y - cy) / g_cfg.smoothing;
    if (fabsf(dx) < 0.5f && fabsf(dy) < 0.5f) return;
    Nudge(dx, dy);
}