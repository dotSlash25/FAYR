#pragma once
#include "../../external/raylib/src/raylib.h"

void fayrCreateWindow(const char *name, int width, int height) {
  InitWindow(width, height, name);
  InitAudioDevice();
}

bool fayrWindowShouldClose() { return WindowShouldClose(); }

void fayrSetFPS(int fps) { SetTargetFPS(fps); }
int fayrGetMaxFPS() { return GetMonitorRefreshRate(GetCurrentMonitor()); }

void fayrDrawMode() { BeginDrawing(); }
void fayrEndDrawMode() { EndDrawing(); }

void fayrCloseWindow() {
  CloseAudioDevice();
  CloseWindow();
}
