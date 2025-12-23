#pragma once
#include <windows.h>

class ScreenWindow
{
private:
    HINSTANCE hInstance;
    HWND hWnd;
    HBITMAP hBmp;
    int width;
    int height;

public:
    ScreenWindow(HINSTANCE hInst);
    void Run();

private:
    static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
};
