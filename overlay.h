#pragma once
#include <windows.h>

bool OverlayInit(HINSTANCE h);
void OverlayShutdown();
void OverlayRender(void (*frame)(), void (*gui)());
extern bool g_overlayRunning;