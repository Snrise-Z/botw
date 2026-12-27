#pragma once

#include <basis/seadTypes.h>
#include "aal/FxInitializeArg.h"

namespace aal {

class FxReverbI3DL2InitializeArg : public FxInitializeArg {
public:
    SEAD_RTTI_OVERRIDE(FxReverbI3DL2InitializeArg, FxInitializeArg)

    FxReverbI3DL2InitializeArg();

    /// Limits used to size the late reverb, decay and early reflection delay lines.
    f32 mMaxReverbDelay;           // 0x0c
    f32 mMinDiffusionPercent;      // 0x10
    f32 mMaxEarlyReflectionDelay;  // 0x14
    s32 mPresetIndex;              // 0x18
};
static_assert(sizeof(FxReverbI3DL2InitializeArg) == 0x20,
              "aal::FxReverbI3DL2InitializeArg size mismatch");

}  // namespace aal
