#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

/// One cell of a speaker balance unifier area. Tracks the position registered nearest to the
/// listener so that the area can derive the speaker balance from it.
class SpeakerBalanceUnifierAreaSegment {
public:
    SpeakerBalanceUnifierAreaSegment();

    void reset();
    bool setSquaredDistanceIfNear(f32 squaredDistance);

private:
    /* 0x00 */ sead::Vector3f mPosition;
    /* 0x0c */ f32 mSquaredDistance;
    /* 0x10 */ f32 mSquaredDistance2;  // only reset by the code decompiled so far
    /* 0x14 */ bool mIsNear;
};
KSYS_CHECK_SIZE_NX150(SpeakerBalanceUnifierAreaSegment, 0x18);

}  // namespace aal
