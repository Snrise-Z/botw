#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Graphics/gfxEnvCubeMapCapture.h"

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

    /// Sets the graphics map mode selected during stage initialization.
    void setMapType(u8 type);
    void setRainRatio(float rain_ratio, float rain_intensity);

    /// Sets the lens flare preset to @a preset_index. A negative index disables the lens flare,
    /// otherwise the index is loaded into the lens flare effect.
    /// The body (0x7100f2ddf0) has not been decompiled yet; only its signature is known.
    void setLensFlarePreset(int preset_index);

    /// Returns the screen that was registered last (the head of the screen list), or null.
    uking::Screen* getRegisteredScreen();
    /// Unregisters @a screen if it is the head of the screen list.
    void unregisterScreen(uking::Screen* screen);

    /// The two functions below have not been decompiled yet, so only their signatures and
    /// effects are known and the names are guesses; the function list calls them
    /// Graphics::__auto11 and Graphics::__auto9.
    /// @{
    /// Toggles the rune scope state: a bit of the graphics flags and a flag of one of its
    /// sub-objects are set or cleared.
    void setRuneScopeState(bool active);
    /// Sets the mode of the rune scope: 0 when no rune is being aimed, 1..5 for the aimed rune.
    void setRuneScopeType(s32 mode);
    /// @}

    /// Returns the environment cube map capture, if it has been created.
    gfx::EnvCubeMapCapture* getEnvCubeMapCapture() const { return mEnvCubeMapCapture; }

    /// Runs after a stage finished loading; the function list calls it Graphics::__auto1.
    void __auto1();
    /// Waits for the graphics resources of the current stage to be created; the function list
    /// calls it nullsub_4128. Not decompiled yet (the body is empty in this build).
    void waitForResourceCreation();

private:
    u8 _20[0xa98];                               // 0x020
    gfx::EnvCubeMapCapture* mEnvCubeMapCapture;  // 0xab8
};

}  // namespace ksys
