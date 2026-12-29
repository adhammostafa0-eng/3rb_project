#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tlhelp32.h>
#include <string>
#include "mem.h"
#include "sdk.h"
#include "config.h"
#include "overlay.h"

extern void DrawMenu();
extern void DrawMarkers(const Scene&, float, float);
extern void DrawRadar(const Scene&, float, float);
extern void DrawReticle(float, float);
extern void RunAssist(const Scene&, float, float);
void AngleWriterStart();
void AngleWriterStop();

static Scene g_scene;
static CRITICAL_SECTION g_lock;
static volatile bool g_run = true;
static volatile bool g_linked = false;
static std::wstring g_cfgPath;

static DWORD WINAPI Sampler(LPVOID) {
    while (g_run) {
        if (!g_mem.Ok()) g_mem.Open();
        if (g_mem.Ok() && !g_linked) {
            DWORD id = 0;
            HANDLE sn = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
            PROCESSENTRY32W pe{ sizeof(pe) };
            if (Process32FirstW(sn, &pe)) do {
                if (_wcsicmp(pe.szExeFile, L"ROB RUN.exe") == 0) { id = pe.th32ProcessID; break; }
            } while (Process32NextW(sn, &pe));
            CloseHandle(sn);
            if (id && g_mem.Attach(id)) g_linked = true;
        }
        if (g_linked) {
            Scene tmp;
            if (Capture(tmp)) {
                EnterCriticalSection(&g_lock);
                g_scene = tmp;
                LeaveCriticalSection(&g_lock);
            }
        }
        Sleep(8);
    }
    return 0;
}

static void OnFrame() {
    float sw = (float)GetSystemMetrics(SM_CXSCREEN);
    float sh = (float)GetSystemMetrics(SM_CYSCREEN);
    EnterCriticalSection(&g_lock);
    Scene s = g_scene;
    LeaveCriticalSection(&g_lock);
    DrawMarkers(s, sw, sh);
    DrawRadar(s, sw, sh);
    DrawReticle(sw, sh);
    RunAssist(s, sw, sh);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, LPWSTR, int) {
    InitializeCriticalSection(&g_lock);
    wchar_t ap[MAX_PATH];
    GetEnvironmentVariableW(L"APPDATA", ap, MAX_PATH);
    std::wstring dir = std::wstring(ap) + L"\\3rb";
    CreateDirectoryW(dir.c_str(), nullptr);
    g_cfgPath = dir + L"\\cfg.ini";
    g_cfg.Load(g_cfgPath);

    wchar_t self[MAX_PATH]; GetModuleFileNameW(nullptr, self, MAX_PATH);
    std::wstring here = self;
    here = here.substr(0, here.find_last_of(L'\\') + 1);
    g_layout.Load(here + L"layout.ini");

    if (!OverlayInit(hInst)) return 1;
    CreateThread(nullptr, 0, Sampler, nullptr, 0, nullptr);
    AngleWriterStart();

    while (g_run) {
        if (GetAsyncKeyState(VK_INSERT) & 1) g_cfg.menuOpen = !g_cfg.menuOpen;
        if (GetAsyncKeyState(VK_F1) & 1) g_cfg.markers = !g_cfg.markers;
        if (GetAsyncKeyState(VK_END) & 1) g_run = false;
        OverlayRender(OnFrame, DrawMenu);
        Sleep(1);
    }
    g_cfg.Save(g_cfgPath);
    AngleWriterStop();
    OverlayShutdown();
    g_mem.Close();
    return 0;
}