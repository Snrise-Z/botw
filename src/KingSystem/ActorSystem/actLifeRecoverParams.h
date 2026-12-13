#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {

class Actor;

/// Parameters used to initialise a LifeRecoverInfo. Filled in by getLifeRecoverParams.
struct LifeRecoverParams {
    /* 0x00 */ s32 mExtraHpMax;
    /* 0x04 */ s32 mMaxLife;
    /* 0x08 */ f32 mRecoverFactor;
    /* 0x0c */ f32 mInitialCounter;
    /* 0x10 */ f32 mCounterReset;
    /* 0x14 */ u8 mEnabled;
};

/// Fills in the life recovery parameters for the given actor. The values depend on the
/// actor's max life, its tags, profile and name.
void getLifeRecoverParams(LifeRecoverParams* params, Actor* actor);

}  // namespace ksys::act
