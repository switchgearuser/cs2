#include "overlay.hpp"
#include "config.hpp"

#include <dwmapi.h>
#include <cmath>

static const wchar_t* kClassName = L"CS2OverlayWndClass";

static void ToggleClickThrough(HWND hwnd, bool enable) {
  LONG ex = GetWindowLong(hwnd, GWL_EXSTYLE);
  if (enable) ex |= WS_EX_TRANSPARENT; else ex &= ~WS_EX_TRANSPARENT;
  SetWindowLong(hwnd, GWL_EXSTYLE, ex);
}

static void DrawCircle(HDC hdc, int cx, int cy, int radius, COLORREF color, int thickness) {
  HPEN pen = CreatePen(PS_SOLID, thickness, color);
  HGDIOBJ oldPen = SelectObject(hdc, pen);
  HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(HOLLOW_BRUSH));
  Ellipse(hdc, cx - radius, cy - radius, cx + radius, cy + radius);
  SelectObject(hdc, oldBrush);
  SelectObject(hdc, oldPen);
  DeleteObject(pen);
}

static void DrawCrosshair(HDC hdc, int cx, int cy, COLORREF color) {
  HPEN pen = CreatePen(PS_SOLID, 3, color);
  HGDIOBJ oldPen = SelectObject(hdc, pen);
  MoveToEx(hdc, cx - 13, cy, nullptr);
  LineTo(hdc, cx + 14, cy);
  MoveToEx(hdc, cx, cy - 13, nullptr);
  LineTo(hdc, cx, cy + 14);
  SelectObject(hdc, oldPen);
  DeleteObject(pen);
}

HWND CreateOverlayWindow(HINSTANCE hInstance) {
  WNDCLASSEXW wc{};
  wc.cbSize = sizeof(wc);
  wc.lpfnWndProc = WndProc;
  wc.hInstance = hInstance;
  wc.lpszClassName = kClassName;
  wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
  RegisterClassExW(&wc);

  RECT rc; GetWindowRect(GetDesktopWindow(), &rc);

  HWND hwnd = CreateWindowExW(
    WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW, // toolwindow avoids taskbar icon
    kClassName,
    L"CS2 Overlay",
    WS_POPUP,
    rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top,
    nullptr, nullptr, hInstance, nullptr);

  // Transparent background and per-pixel alpha
  MARGINS margins = {-1};
  DwmExtendFrameIntoClientArea(hwnd, &margins);
  SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 255, LWA_ALPHA);

  // Click-through
  ToggleClickThrough(hwnd, true);

  ShowWindow(hwnd, SW_SHOW);
  UpdateWindow(hwnd);
  return hwnd;
}

void RenderOverlay(HWND hwnd, HDC hdc) {
  RECT rc; GetClientRect(hwnd, &rc);
  int w = rc.right - rc.left;
  int h = rc.bottom - rc.top;
  int cx = w / 2, cy = h / 2;

  // Clear by drawing a transparent rect (nothing needed for layered + extended frame)

  if (config.visuals.crosshair) {
    COLORREF c = RGB(config.visuals.crosshairColor[0], config.visuals.crosshairColor[1], config.visuals.crosshairColor[2]);
    DrawCrosshair(hdc, cx, cy, c);
  }

  if (config.aim.showFov) {
    COLORREF c = RGB(config.aim.fovColor[0], config.aim.fovColor[1], config.aim.fovColor[2]);
    // simple pixel radius approximation for demo
    int radius = static_cast<int>(std::tanf(config.aim.fov * 3.14159265f / 180.0f / 2.0f) * (w / 2.0f));
    radius = max(2, min(radius, min(w, h) / 2));
    DrawCircle(hdc, cx, cy, radius, c, config.aim.fovThickness);
  }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
  switch (msg) {
    case WM_KEYDOWN: {
      if (wParam == VK_END) { PostQuitMessage(0); return 0; }
      if (wParam == VK_F8) { config.visuals.crosshair = !config.visuals.crosshair; InvalidateRect(hwnd, nullptr, TRUE); }
      if (wParam == VK_F9) { config.aim.showFov = !config.aim.showFov; InvalidateRect(hwnd, nullptr, TRUE); }
      return 0;
    }
    case WM_ERASEBKGND:
      return 1; // no flicker
    case WM_PAINT: {
      PAINTSTRUCT ps; HDC hdc = BeginPaint(hwnd, &ps);
      SetBkMode(hdc, TRANSPARENT);
      RenderOverlay(hwnd, hdc);
      EndPaint(hwnd, &ps);
      return 0;
    }
    case WM_SIZE:
      InvalidateRect(hwnd, nullptr, TRUE);
      return 0;
    case WM_DESTROY:
      PostQuitMessage(0);
      return 0;
    default: return DefWindowProc(hwnd, msg, wParam, lParam);
  }
}