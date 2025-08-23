#pragma once

#include <windows.h>

struct EspWin {
  bool distance = false;
};

struct VisualsWin {
  bool crosshair = true;
  int crosshairColor[3] = {0, 255, 0};
};

struct AimWin {
  bool showFov = true;
  int fov = 90;
  int fovThickness = 1;
  int fovColor[3] = {255, 255, 255};
  char key = 'C';
  float smoothing = 0.0f;
  int targetBone = 6;
};

struct ConfigWin {
  VisualsWin visuals;
  AimWin aim;
  EspWin esp;
  bool running = true;
};

inline ConfigWin config;