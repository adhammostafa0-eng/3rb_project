#include "config.h"
#include <windows.h>

static const wchar_t* SEC = L"cfg";
static const wchar_t* g_path = L"";

static void B(const wchar_t* k, bool& v, bool d) {
    v = GetPrivateProfileIntW(SEC, k, d ? 1 : 0, g_path) != 0;
}
static void F(const wchar_t* k, float& v) {
    wchar_t b[32]; swprintf_s(b, L"%f", v);
    GetPrivateProfileStringW(SEC, k, b, b, 32, g_path);
    v = (float)_wtof(b);
}
static void I(const wchar_t* k, int& v) { v = GetPrivateProfileIntW(SEC, k, v, g_path); }

void Config::Load(const std::wstring& p) {
    g_path = p.c_str();
    B(L"markers", markers, true); B(L"boxes", boxes, true); B(L"fill", fill, true);
    B(L"labels", labels, true); B(L"range", range, true); B(L"bars", bars, true);
    B(L"lines", lines, false); B(L"radar", radar, true); B(L"reticle", reticle, true);
    B(L"drawRadius", drawRadius, true);
    B(L"groupA", groupA, true); B(L"groupB", groupB, true); B(L"groupC", groupC, true);
    F(L"maxRange", maxRange);
    F(L"colourR", colour[0]); F(L"colourG", colour[1]); F(L"colourB", colour[2]);
    B(L"assist", assist, false); F(L"radius", radius); F(L"smoothing", smoothing);
    F(L"assistRange", assistRange); I(L"assistKey", assistKey);
    B(L"angles", angles, false); B(L"restore", restore, true);
    B(L"flipYaw", flipYaw, false); B(L"flipPitch", flipPitch, false);
    I(L"angleMode", angleMode); I(L"hold", hold);
}

void Config::Save(const std::wstring& p) {
    auto WB = [&](const wchar_t* k, bool v) {
        WritePrivateProfileStringW(SEC, k, v ? L"1" : L"0", p.c_str());
    };
    auto WF = [&](const wchar_t* k, float v) {
        wchar_t b[32]; swprintf_s(b, L"%f", v);
        WritePrivateProfileStringW(SEC, k, b, p.c_str());
    };
    auto WI = [&](const wchar_t* k, int v) {
        wchar_t b[16]; swprintf_s(b, L"%d", v);
        WritePrivateProfileStringW(SEC, k, b, p.c_str());
    };
    WB(L"markers", markers); WB(L"boxes", boxes); WB(L"fill", fill); WB(L"labels", labels);
    WB(L"range", range); WB(L"bars", bars); WB(L"lines", lines); WB(L"radar", radar);
    WB(L"reticle", reticle); WB(L"drawRadius", drawRadius);
    WB(L"groupA", groupA); WB(L"groupB", groupB); WB(L"groupC", groupC);
    WF(L"maxRange", maxRange);
    WF(L"colourR", colour[0]); WF(L"colourG", colour[1]); WF(L"colourB", colour[2]);
    WB(L"assist", assist); WF(L"radius", radius); WF(L"smoothing", smoothing);
    WF(L"assistRange", assistRange); WI(L"assistKey", assistKey);
    WB(L"angles", angles); WB(L"restore", restore);
    WB(L"flipYaw", flipYaw); WB(L"flipPitch", flipPitch);
    WI(L"angleMode", angleMode); WI(L"hold", hold);
}