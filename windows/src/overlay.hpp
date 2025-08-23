#pragma once

#include <windows.h>

HWND CreateOverlayWindow(HINSTANCE hInstance);
void RenderOverlay(HWND hwnd, HDC hdc);

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);