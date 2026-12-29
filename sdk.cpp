#include "sdk.h"

uint64_t Ptr(uint64_t at) { return g_mem.Read<uint64_t>(at); }

std::string Str(uint64_t at) {
    uint64_t s = Ptr(at);
    if (!s) return {};
    int len = g_mem.Read<int>(s + 0x10);
    if (len <= 0 || len > 64) return {};
    std::vector<char> b(len * 2 + 2);
    if (!g_mem.Read(s + 0x14, b.data(), len * 2)) return {};
    std::string out;
    for (int i = 0; i < len; i++) out.push_back(b[i * 2]);
    return out;
}

V3 Vec3At(uint64_t node) {
    M4 m{};
    if (!node || !g_mem.Read(node + g_layout.matrix, &m, sizeof(m))) return {};
    return { m.m[0][3], m.m[1][3], m.m[2][3] };
}

uint64_t TopNode(uint64_t entity) {
    if (!g_layout.topNode) return 0;
    return Ptr(entity + g_layout.topNode);
}

bool Capture(Scene& s) {
    s.entities.clear();
    uint64_t base = g_mem.Base();
    if (!base) return false;

    uint64_t cam = Ptr(base + g_layout.view);
    if (!cam) return false;
    M4 vm{}, pm{};
    if (!g_mem.Read(cam + g_layout.viewMat, &vm, sizeof(vm))) return false;
    if (!g_mem.Read(cam + g_layout.projMat, &pm, sizeof(pm))) return false;
    s.viewProj = Mul(pm, vm);

    uint64_t self = Ptr(base + g_layout.localActor);
    if (!self) return false;
    s.eye = Vec3At(Ptr(self + g_layout.node));

    uint64_t list = Ptr(base + g_layout.entityList);
    if (!list) return false;
    uint64_t items = Ptr(list + g_layout.listOffset);
    int count = g_mem.Read<int>(list + g_layout.listCount);
    if (!items || count <= 0 || count > 256) return false;

    for (int i = 0; i < count; i++) {
        uint64_t e = Ptr(items + i * g_layout.listStride);
        if (!e || e == self) continue;
        Entity it{};
        it.address = e;
        uint64_t n = Ptr(e + g_layout.node);
        if (!n) continue;
        it.bottom = Vec3At(n);
        it.top = it.bottom; it.top.y += 1.62f;
        uint64_t tn = TopNode(e);
        if (tn) { V3 p = Vec3At(tn); if (p.x || p.y || p.z) it.top = p; }
        it.vital = g_mem.Read<float>(e + g_layout.vital);
        it.vitalMax = g_layout.vitalMax ? g_mem.Read<float>(e + g_layout.vitalMax) : 100.f;
        it.group = g_mem.Read<int>(e + g_layout.group);
        if (g_layout.label) it.label = Str(e + g_layout.label);
        if (g_layout.dead && g_mem.Read<unsigned char>(e + g_layout.dead)) continue;
        it.range = Dist(it.bottom, s.eye);
        it.ok = true;
        s.entities.push_back(it);
    }
    return true;
}