#include "KeyboardHook.h"
#include <iostream>

HHOOK KeyboardHook::s_hook = NULL;

KeyboardHook::KeyboardHook() {}
KeyboardHook::~KeyboardHook()
{
    Uninstall();
}

bool KeyboardHook::Install()
{
    s_hook = SetWindowsHookExA(
        WH_KEYBOARD_LL,
        HookProc,
        GetModuleHandleA(NULL),
        0
    );
    return s_hook != NULL;
}

void KeyboardHook::Uninstall()
{
    if (s_hook)
    {
        UnhookWindowsHookEx(s_hook);
        s_hook = NULL;
    }
}

std::string KeyboardHook::GetKeyName(DWORD vkCode)
{
    char name[128] = {};
    UINT sc = MapVirtualKeyA(vkCode, MAPVK_VK_TO_VSC);
    GetKeyNameTextA(sc << 16, name, sizeof(name));
    return name;
}

LRESULT CALLBACK KeyboardHook::HookProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode == HC_ACTION && wParam == WM_KEYDOWN)
    {
        auto* kb = (KBDLLHOOKSTRUCT*)lParam;
        std::cout << "Key: "
                  << GetKeyName(kb->vkCode)
                  << " (" << kb->vkCode << ")\n";
    }
    return CallNextHookEx(s_hook, nCode, wParam, lParam);
}
