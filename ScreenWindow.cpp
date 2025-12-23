#include "ScreenWindow.h"
#include <windows.h>
#include <iostream>

ScreenWindow::ScreenWindow(HINSTANCE hInst)
    : hInstance(hInst), hWnd(NULL), hBmp(NULL)
{
    width = 800;  
    height = 600;
}

void ScreenWindow::Run()
{

    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "ScreenClass";

    if (!RegisterClassA(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        MessageBoxA(NULL, "RegisterClassA failed", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    // Создаём окно
    hWnd = CreateWindowExA(
        0,
        "ScreenClass",
        "Screen Window",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        100, 100, width, height, 
        NULL, NULL, hInstance, this
    );

    if (!hWnd) {
        MessageBoxA(NULL, "Failed to create window", "Error", MB_OK | MB_ICONERROR);
        return;
    }

    ShowWindow(hWnd, SW_SHOW);
    UpdateWindow(hWnd);

    SetTimer(hWnd, 1, 16, NULL);


    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

LRESULT CALLBACK ScreenWindow::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    ScreenWindow* self;

    if (msg == WM_NCCREATE)
    {
        self = (ScreenWindow*)((CREATESTRUCT*)lParam)->lpCreateParams;
        SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)self);
        return TRUE;
    }

    self = (ScreenWindow*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
    if (!self) return DefWindowProc(hWnd, msg, wParam, lParam);

    switch (msg)
    {
        case WM_TIMER:
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;

        case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);

            HDC screenDC = GetDC(NULL);              
            HDC memDC = CreateCompatibleDC(screenDC); 

            if (!self->hBmp)
                self->hBmp = CreateCompatibleBitmap(screenDC, self->width, self->height);

            SelectObject(memDC, self->hBmp);

   
            BitBlt(memDC, 0, 0, self->width, self->height, screenDC, 0, 0, SRCCOPY);


            BitBlt(hdc, 0, 0, self->width, self->height, memDC, 0, 0, SRCCOPY);

            DeleteDC(memDC);
            ReleaseDC(NULL, screenDC);

            EndPaint(hWnd, &ps);
            return 0;
        }

        case WM_DESTROY:
            if (self->hBmp) DeleteObject(self->hBmp);
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProc(hWnd, msg, wParam, lParam);
}
