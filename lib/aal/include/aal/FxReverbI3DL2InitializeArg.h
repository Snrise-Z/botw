#pragma once

#include <basis/seadTypes.h>
#include "aal/FxInitializeArg.h"

namespace aal {

class FxReverbI3DL2InitializeArg : public FxInitializeArg {
public:
    SEAD_RTTI_OVERRIDE(FxReverbI3DL2InitializeArg, FxInitializeArg)

    FxReverbI3DL2InitializeArg();

    f32 _0c;  // 0x0c
    f32 _10;  // 0x10
    f32 _14;  // 0x14
    u32 _18;  // 0x18
    u32 _1c;  // 0x1c
};
static_assert(sizeof(FxReverbI3DL2InitializeArg) == 0x20,
              "aal::FxReverbI3DL2InitializeArg size mismatch");

}  // namespace aal
