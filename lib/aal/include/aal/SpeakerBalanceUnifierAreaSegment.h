#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

/// One angular sector of a speaker balance unifier area. Each sector keeps the registered
/// position with the smallest distance so that the balance can be derived from it.
class SpeakerBalanceUnifierAreaSegment {
public:
    SpeakerBalanceUnifierAreaSegment();

    void reset();

    /// Records @p squaredDistance if it is smaller than the previously recorded one. Returns
    /// whether the distance was recorded.
    bool setSquaredDistanceIfNear(f32 squaredDistance);

    /* 0x00 */ sead::Vector3f mPosition;
    /* 0x0c */ f32 mSquaredDistance;
    /* 0x10 */ f32 mSquaredHorizontalDistance;
    /* 0x14 */ bool mSet;
};
KSYS_CHECK_SIZE_NX150(SpeakerBalanceUnifierAreaSegment, 0x18);

}  // namespace aal
