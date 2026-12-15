#include "aal/SpeakerBalanceUnifierAreaSegment.h"

#include <cfloat>

#include <math/seadVector.h>

namespace aal {

SpeakerBalanceUnifierAreaSegment::SpeakerBalanceUnifierAreaSegment()
    : mPosition(sead::Vector3f::zero), mSquaredDistance(FLT_MAX),
      mSquaredHorizontalDistance(FLT_MAX), mSet(false) {}

void SpeakerBalanceUnifierAreaSegment::reset() {
    mPosition = sead::Vector3f::zero;
    mSquaredDistance = FLT_MAX;
    mSquaredHorizontalDistance = FLT_MAX;
    mSet = false;
}

bool SpeakerBalanceUnifierAreaSegment::setSquaredDistanceIfNear(f32 squaredDistance) {
    if (mSquaredDistance > squaredDistance) {
        mSquaredDistance = squaredDistance;
        mSet = true;
        return true;
    }

    return false;
}

}  // namespace aal
