#pragma once

namespace peach::system::OS
{
#ifdef PEACH_MACOS
    void fixWindowColorSpace();
#elif PEACH_WINDOWS
    void setDarkMode();
#endif
}