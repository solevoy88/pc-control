#pragma once
#include <windows.h>
#include <string>

class KeyboardHook
{
public:
    KeyboardHook();
    ~KeyboardHook();

    bool Install();
    void Uninstall();

private:
    static LRESULT CALLBACK HookProc(int nCode, WPARAM wParam, LPARAM lParam);
    static std::string GetKeyName(DWORD vkCode);

private:
    static HHOOK s_hook;
};
