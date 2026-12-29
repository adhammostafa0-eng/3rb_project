#include "imgui.h"
#include "sdk.h"
#include "config.h"

static bool GroupOn(int g) {
    if (g == 0) return g_cfg.groupA;
    if (g == 1) return g_cfg.groupB;
    return g_cfg.groupC;
}

void DrawMarkers(const Scene& s, float sw, float sh) {
    if (!g_cfg.markers) return;
    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    const ImU32 col = ImGui::ColorConvertFloat4ToU32(
        ImVec4(g_cfg.colour[0], g_cfg.colour[1], g_cfg.colour[2], 1.f));

    for (const auto& e : s.entities) {
        if (!e.ok || e.range > g_cfg.maxRange || !GroupOn(e.group)) continue;
        V2 t{}, b{};
        if (!WorldToScreen(e.top, s.viewProj, sw, sh, t)) continue;
        if (!WorldToScreen(e.bottom, s.viewProj, sw, sh, b)) continue;
        float h = b.y - t.y;
        if (h < 2.f) continue;
        float wd = h * 0.45f;
        float x = t.x - wd * 0.5f;

        if (g_cfg.fill)
            dl->AddRectFilled(ImVec2(x, t.y), ImVec2(x + wd, b.y), IM_COL32(200, 160, 40, 45));
        if (g_cfg.boxes)
            dl->AddRect(ImVec2(x, t.y), ImVec2(x + wd, b.y), col, 0, 0, 1.5f);
        if (g_cfg.bars && e.vitalMax > 0) {
            float f = e.vital / e.vitalMax; if (f > 1) f = 1; if (f < 0) f = 0;
            dl->AddRectFilled(ImVec2(x - 5, t.y), ImVec2(x - 2, b.y), IM_COL32(0,0,0,140));
            dl->AddRectFilled(ImVec2(x - 5, b.y - h * f), ImVec2(x - 2, b.y),
                              IM_COL32((int)(255*(1-f)), (int)(255*f), 40, 220));
        }
        if (g_cfg.lines)
            dl->AddLine(ImVec2(sw * 0.5f, sh), ImVec2(b.x, b.y), col, 1.f);
        float ty = t.y - 15.f;
        if (g_cfg.labels && !e.label.empty()) {
            dl->AddText(ImVec2(t.x - 20, ty), IM_COL32_WHITE, e.label.c_str());
            ty -= 14.f;
        }
        if (g_cfg.range) {
            char txt[32]; sprintf_s(txt, "%.0fm", e.range);
            dl->AddText(ImVec2(t.x - 12, ty), IM_COL32(200,200,200,255), txt);
        }
    }
}

void DrawRadar(const Scene& s, float sw, float sh) {
    if (!g_cfg.radar) return;
    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    float r = 110.f;
    ImVec2 c(sw * 0.5f, sh - r - 24.f);
    dl->AddCircleFilled(c, r, IM_COL32(10,10,10,120));
    dl->AddCircle(c, r, IM_COL32(200,160,40,180), 64, 1.5f);
    for (const auto& e : s.entities) {
        if (!e.ok || e.range > g_cfg.maxRange || !GroupOn(e.group)) continue;
        float k = r / g_cfg.maxRange;
        dl->AddCircleFilled(ImVec2(c.x + (e.bottom.x - s.eye.x) * k,
                                   c.y + (e.bottom.z - s.eye.z) * k),
                            3.f, IM_COL32(230,190,60,230));
    }
}

void DrawReticle(float sw, float sh) {
    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    if (g_cfg.reticle) {
        dl->AddLine(ImVec2(sw*0.5f-7, sh*0.5f), ImVec2(sw*0.5f+7, sh*0.5f), IM_COL32_WHITE, 1.f);
        dl->AddLine(ImVec2(sw*0.5f, sh*0.5f-7), ImVec2(sw*0.5f, sh*0.5f+7), IM_COL32_WHITE, 1.f);
    }
    if (g_cfg.drawRadius && g_cfg.assist)
        dl->AddCircle(ImVec2(sw*0.5f, sh*0.5f), g_cfg.radius, IM_COL32(200,160,40,120), 64, 1.f);
}