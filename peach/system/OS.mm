#include "peach/system/OS.hpp"

#include "peach/system/Window.hpp"
#include <Cocoa/Cocoa.h>


namespace peach::system::OS{
    void fixWindowColorSpace() {
       auto nativeWindow = (NSWindow*)Window::getHandle();

       if (nativeWindow == nullptr) {
           return;
       }

       [nativeWindow setColorSpace: [NSColorSpace sRGBColorSpace]];
    }
}
