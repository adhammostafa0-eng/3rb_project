#pragma once
#include <windows.h>
#include <cstdint>
#include <string>

// Filled from layout.ini. Statics are RVAs from the module base; the rest are
// byte offsets inside the named type. 0 means unused.
struct Layout {
    uint64_t localActor = 0, entityList = 0, view = 0;
    uint64_t listOffset = 0, listCount = 0, listStride = 8;
    uint64_t node = 0, vital = 0, vitalMax = 0, group = 0, label = 0, dead = 0;
    uint64_t matrix = 0x38, topNode = 0;
    uint64_t viewMat = 0, projMat = 0;
    uint64_t yaw = 0, pitch = 0, shots = 0;

    bool Load(const std::wstring& p) {
        auto G = [&](const wchar_t* k) {
            return (uint64_t)GetPrivateProfileIntW(L"layout", k, 0, p.c_str());
        };
        localActor = G(L"localActor"); entityList = G(L"entityList"); view = G(L"view");
        listOffset = G(L"listOffset"); listCount = G(L"listCount");
        uint64_t st = G(L"listStride"); listStride = st ? st : 8;
        node = G(L"node"); vital = G(L"vital"); vitalMax = G(L"vitalMax");
        group = G(L"group"); label = G(L"label"); dead = G(L"dead");
        uint64_t mx = G(L"matrix"); matrix = mx ? mx : 0x38;
        topNode = G(L"topNode"); viewMat = G(L"viewMat"); projMat = G(L"projMat");
        yaw = G(L"yaw"); pitch = G(L"pitch"); shots = G(L"shots");
        return true;
    }
    bool Ready() const { return localActor && entityList && view && node; }
};

inline Layout g_layout;