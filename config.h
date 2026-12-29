#pragma once
#include <string>

struct Config {
    bool markers = true, boxes = true, fill = true, labels = true;
    bool range = true, bars = true, lines = false, radar = true, reticle = true;
    bool drawRadius = true, groupA = true, groupB = true, groupC = true;
    float maxRange = 300.f;
    float colour[3] = { 0.83f, 0.67f, 0.16f };
    bool assist = false;
    float radius = 120.f, smoothing = 4.f, assistRange = 200.f;
    int assistKey = 0x02;
    bool angles = false, restore = true, flipYaw = false, flipPitch = false;
    int angleMode = 0, hold = 90;
    bool menuOpen = true;
    void Load(const std::wstring& p);
    void Save(const std::wstring& p);
};

inline Config g_cfg;