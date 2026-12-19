#include "peach/system/OS.hpp"


#ifdef PEACH_WINDOWS
#include "peach/system/Window.hpp"
#include "external/fix_win32_compatibility.h" // should be included before dwmapi.h
#include "dwmapi.h"
#endif

namespace peach::system::OS
{
#ifdef PEACH_WINDOWS
    void setDarkMode()
    {
        constexpr int darkMode = 1;

        const auto window = static_cast<HWND>(Window::getHandle());
        // ReSharper disable once CppFunctionResultShouldBeUsed
        DwmSetWindowAttribute(window, 20, &darkMode, sizeof(darkMode));
        UpdateWindow(window);
    }
#endif
}
