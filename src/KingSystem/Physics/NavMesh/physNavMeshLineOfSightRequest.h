#pragma once

#include <basis/seadTypes.h>
#include <limits>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// A direct path to a target position or along a direction for a specified distance.
struct NavMeshLineOfSightRequest {
    static const f32 cDefaultSearchTolerance;

    /// A NaN in any component selects the character's position.
    /* 0x00 */ sead::Vector3f mStart{std::numeric_limits<f32>::quiet_NaN(),
                                     std::numeric_limits<f32>::quiet_NaN(),
                                     std::numeric_limits<f32>::quiet_NaN()};
    /// A negative radius selects the character's scaled search radius.
    /* 0x0c */ f32 mRadius = -1.0f;
    /* 0x10 */ sead::Vector3f mTarget = sead::Vector3f::zero;
    /* 0x1c */ sead::Vector3f mDirection = sead::Vector3f::ex;
    /// A negative distance selects mTarget instead of mDirection.
    /* 0x28 */ f32 mDistance = -1.0f;
    /// Tolerance for finding nearby nav mesh faces at the endpoints.
    /* 0x2c */ f32 mSearchTolerance = cDefaultSearchTolerance;
    /// -1 uses the character's filter; -2 disables filtering.
    /* 0x30 */ s8 mFilter = -1;
};
KSYS_CHECK_SIZE_NX150(NavMeshLineOfSightRequest, 0x34);

}  // namespace ksys::phys
