#pragma once
#include "mem.h"
#include "math.h"
#include "offsets.h"
#include <vector>
#include <string>

struct Entity {
    uint64_t address = 0;
    V3 top{}, bottom{};
    float vital = 0, vitalMax = 0;
    int group = 0;
    std::string label;
    float range = 0;
    bool ok = false;
};

struct Scene {
    V3 eye{};
    M4 viewProj{};
    std::vector<Entity> entities;
};

uint64_t Ptr(uint64_t at);
std::string Str(uint64_t at);
V3 Vec3At(uint64_t node);
uint64_t TopNode(uint64_t entity);
bool Capture(Scene& s);