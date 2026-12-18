#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/System/VFRValue.h"

namespace uking::act {

/// A single unit (one sub-model) of a swarm. Only the members needed so far have been modelled.
class SwarmUnitBase {
    SEAD_RTTI_BASE(SwarmUnitBase)
public:
    /// The unit's local transform within the swarm; its translation is the unit's position.
    /* 0x08 */ sead::Matrix34f mLocalMtx;
    /// The unit's local position, which is smoothed towards its target position.
    /* 0x38 */ ksys::VFRVec3f mPos;
    /// How fast mPos follows its target position, as a lerp factor.
    /* 0x5c */ f32 mSubAccRate{};
};

}  // namespace uking::act
