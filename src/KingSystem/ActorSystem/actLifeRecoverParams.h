#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {

/// Parameters used to initialise a LifeRecoverInfo. Filled in by getLifeRecoverParams.
struct LifeRecoverParams {
    /* 0x00 */ s32 mExtraHpMax;
    /* 0x04 */ s32 mMaxLife;
    /* 0x08 */ f32 mRecoverFactor;
    /* 0x0c */ f32 mInitialCounter;
    /* 0x10 */ f32 mCounterReset;
    /* 0x14 */ u8 mEnabled;
};

}  // namespace ksys::act
