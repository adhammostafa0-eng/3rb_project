#include "imgui.h"
#include "config.h"

void DrawMenu() {
    if (!g_cfg.menuOpen) return;
    ImGui::SetNextWindowSize(ImVec2(420, 560), ImGuiCond_FirstUseEver);
    ImGui::Begin("3RB // overlay", &g_cfg.menuOpen);

    if (ImGui::CollapsingHeader("Markers", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Checkbox("Master", &g_cfg.markers);
        ImGui::Checkbox("Boxes", &g_cfg.boxes);
        ImGui::Checkbox("Fill", &g_cfg.fill);
        ImGui::Checkbox("Labels", &g_cfg.labels);
        ImGui::Checkbox("Range", &g_cfg.range);
        ImGui::Checkbox("Bars", &g_cfg.bars);
        ImGui::Checkbox("Lines", &g_cfg.lines);
        ImGui::SliderFloat("Max range", &g_cfg.maxRange, 20.f, 800.f, "%.0f m");
        ImGui::ColorEdit3("Colour", g_cfg.colour);
    }
    if (ImGui::CollapsingHeader("Groups")) {
        ImGui::Checkbox("Group A", &g_cfg.groupA);
        ImGui::Checkbox("Group B", &g_cfg.groupB);
        ImGui::Checkbox("Group C", &g_cfg.groupC);
    }
    if (ImGui::CollapsingHeader("Assist", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Checkbox("Enable", &g_cfg.assist);
        ImGui::SliderFloat("Radius", &g_cfg.radius, 10.f, 400.f, "%.0f px");
        ImGui::SliderFloat("Smoothing", &g_cfg.smoothing, 1.f, 20.f, "%.1f");
        ImGui::SliderFloat("Range", &g_cfg.assistRange, 20.f, 500.f, "%.0f m");
        ImGui::Separator();
        ImGui::Checkbox("Angle writer", &g_cfg.angles);
        ImGui::Checkbox("Restore", &g_cfg.restore);
        ImGui::Checkbox("Flip yaw", &g_cfg.flipYaw);
        ImGui::Checkbox("Flip pitch", &g_cfg.flipPitch);
        ImGui::SliderInt("Hold ms", &g_cfg.hold, 10, 300);
        ImGui::RadioButton("On shot", &g_cfg.angleMode, 0);
        ImGui::SameLine();
        ImGui::RadioButton("Always", &g_cfg.angleMode, 1);
    }
    if (ImGui::CollapsingHeader("Surface")) {
        ImGui::Checkbox("Radar", &g_cfg.radar);
        ImGui::Checkbox("Radius ring", &g_cfg.drawRadius);
        ImGui::Checkbox("Reticle", &g_cfg.reticle);
    }
    ImGui::Separator();
    ImGui::TextDisabled("INSERT menu  ·  F1 markers  ·  END quit");
    ImGui::End();
}