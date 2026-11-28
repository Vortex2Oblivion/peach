#include "utilities/MacOS.hpp"

#include "raylib.h"
#include <Cocoa/Cocoa.h>


namespace peach::utilities::MacOS{
    void fixWindowColorSpace() {
       auto nativeWindow = (NSWindow*)GetWindowHandle();

       if (nativeWindow == nullptr) {
           return;
       }

       [nativeWindow setColorSpace: [NSColorSpace sRGBColorSpace]];
    }
}
