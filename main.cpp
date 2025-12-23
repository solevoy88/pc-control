#include <iostream>
#include "ScreenWindow.h"
#include "KeyboardHook.h"

int main()
{
    int x;
    std::cout << "1 - окно\n2 - отслеживание клавиш\n> ";
    std::cin >> x;

    if (x == 1)
    {
        // Запуск окна
        ScreenWindow window(GetModuleHandleA(NULL));
        window.Run();
    }
    else if (x == 2)
    {
        // Запуск клавиатурного хука
        KeyboardHook hook;
        if (!hook.Install()) {
            std::cout << "Ошибка установки хука\n";
            return 1;
        }

        std::cout << "Отслеживание клавиш запущено (ESC — выход)\n";
        MSG msg;
        while (GetMessage(&msg, NULL, 0, 0))
        {
            if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE)
                break;

            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        hook.Uninstall();
    }

    return 0;
}
