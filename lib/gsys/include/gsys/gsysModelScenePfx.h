#pragma once

#include <basis/seadTypes.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelSceneComponent.h"

namespace sead {
class Heap;
}

namespace agl::pfx {
class Bloom;
class DepthOfField;
class HDRCompose;
}  // namespace agl::pfx

namespace gsys {

class ModelSceneContext;
class ParticleScene;

/// The component that owns the scene's particles.
class ModelScenePfx : public ModelSceneComponent, public agl::utl::IParameterObj {
public:
    struct CreateArg {
        CreateArg();

        u32 mNumViews;  // 0x00
    };

    /// The argument passed to the HDR compose replacer callback.
    struct HDRComposeReplacerArg;

    ModelScenePfx();
    ~ModelScenePfx();

    void calcGPU();
    void calcGPUDrawBackGround() const;
    void calcGPUDrawBackGround(ModelSceneContext* context) const;

private:
    friend class ModelScene;

    u8 _280[0x288 - 0x280];  // 0x280
    /// The bloom the scene's post effects are built from.
    agl::pfx::Bloom* mBloom;  // 0x288
    u8 _290[0x298 - 0x290];   // 0x290
    /// The depth of field effect of the scene's post effects.
    agl::pfx::DepthOfField* mDepthOfField;  // 0x298
    u8 _2a0[0x2c0 - 0x2a0];                 // 0x2a0
    /// The HDR compose pass of the scene's post effects.
    agl::pfx::HDRCompose* mHDRCompose;  // 0x2c0
    u8 _2c8[0x2e8 - 0x2c8];             // 0x2c8
};
KSYS_CHECK_SIZE_NX150(ModelScenePfx, 0x2e8);

}  // namespace gsys
