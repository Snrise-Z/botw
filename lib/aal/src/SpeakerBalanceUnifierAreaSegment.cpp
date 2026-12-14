#include "aal/SpeakerBalanceUnifierAreaSegment.h"

#include <cfloat>

#include <math/seadVector.h>

namespace aal {

SpeakerBalanceUnifierAreaSegment::SpeakerBalanceUnifierAreaSegment()
    : mPosition(sead::Vector3f::zero), mSquaredDistance(FLT_MAX), mSquaredDistance2(FLT_MAX),
      mIsNear(false) {}

void SpeakerBalanceUnifierAreaSegment::reset() {
    mPosition = sead::Vector3f::zero;
    mSquaredDistance = FLT_MAX;
    mSquaredDistance2 = FLT_MAX;
    mIsNear = false;
}

bool SpeakerBalanceUnifierAreaSegment::setSquaredDistanceIfNear(f32 squaredDistance) {
    if (mSquaredDistance > squaredDistance) {
        mSquaredDistance = squaredDistance;
        mIsNear = true;
        return true;
    }

    return false;
}

}  // namespace aal
