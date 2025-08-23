#include <windows.h>
#include "overlay.hpp"
#include "config.hpp"
#include "aim.hpp"

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int) {
  HWND hwnd = CreateOverlayWindow(hInstance);
  if (!hwnd) return 1;

  // Start aimbot worker
  StartAimThread();

  MSG msg;
  while (GetMessage(&msg, nullptr, 0, 0)) {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }
  return 0;
}