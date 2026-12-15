#pragma once

#include <basis/seadTypes.h>
#include "aal/FxInitializeArg.h"

namespace aal {

class FxReverbI3DL2InitializeArg : public FxInitializeArg {
public:
    SEAD_RTTI_OVERRIDE(FxReverbI3DL2InitializeArg, FxInitializeArg)

    FxReverbI3DL2InitializeArg();

    /// Initial reflections delay in seconds.
    f32 mReflectionsDelay;  // 0x0c
    /// Initial diffusion, as a percentage.
    f32 mDiffusionPercent;  // 0x10
    /// Initial decay time in seconds.
    f32 mDecayTime;    // 0x14
    s32 mPresetIndex;  // 0x18
    u32 _1c;           // 0x1c
};
static_assert(sizeof(FxReverbI3DL2InitializeArg) == 0x20,
              "aal::FxReverbI3DL2InitializeArg size mismatch");

}  // namespace aal
