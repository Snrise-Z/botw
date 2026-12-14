#pragma once

#include <heap/seadDisposer.h>

namespace uking {
class Screen;
}

// The function list demangles the callee of WeatherMgr::calc_ as `Graphics::setRainRatio` with no
// mangled name, so it is unclear whether the class is really `ksys::Graphics`; the namespace is a
// guess (a global `::Graphics` would clash with sead::Graphics). Fix the namespace/mangled name
// when this class is decompiled.
namespace ksys {

// TODO
class Graphics {
    SEAD_SINGLETON_DISPOSER(Graphics)

public:
    Graphics();
    ~Graphics();

    void setRainRatio(float rain_ratio, float rain_intensity);

    /// Returns the screen that was registered last (the head of the screen list), or null.
    uking::Screen* getRegisteredScreen();
    /// Unregisters @a screen if it is the head of the screen list.
    void unregisterScreen(uking::Screen* screen);
};

}  // namespace ksys
