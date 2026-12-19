#pragma once

#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include "KingSystem/Graphics/gfxEnvCubeMapCapture.h"

namespace agl::pfx {
class Sky;
}

namespace gsys {
class ModelScene;
}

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

    /// Sets the lens flare preset to @a preset_index. A negative index disables the lens flare,
    /// otherwise the index is loaded into the lens flare effect.
    /// The body (0x7100f2ddf0) has not been decompiled yet; only its signature is known.
    void setLensFlarePreset(int preset_index);

    /// Returns the screen that was registered last (the head of the screen list), or null.
    uking::Screen* getRegisteredScreen();
    /// Unregisters @a screen if it is the head of the screen list.
    void unregisterScreen(uking::Screen* screen);

    /// Returns the sky renderer, if it has been created.
    agl::pfx::Sky* getSky() const { return mSky; }
    /// Returns the environment cube map capture, if it has been created.
    gfx::EnvCubeMapCapture* getEnvCubeMapCapture() const { return mEnvCubeMapCapture; }
    /// Returns the first model scene.
    gsys::ModelScene* getModelScene() const {
        return static_cast<gsys::ModelScene*>(mModelScenes.unsafeAt(0));
    }

private:
    u8 _20[0x130];                                  // 0x020
    sead::PtrArray<gsys::ModelScene> mModelScenes;  // 0x150
    u8 _160[0x948];                                 // 0x160
    agl::pfx::Sky* mSky;                            // 0xaa8
    u8 _ab0[0x8];                                   // 0xab0
    gfx::EnvCubeMapCapture* mEnvCubeMapCapture;     // 0xab8
};

}  // namespace ksys
