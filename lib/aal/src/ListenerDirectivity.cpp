#include "aal/ListenerDirectivity.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "aal/Meter.h"

namespace aal {

// NON_MATCHING: the compiler emits the mInitialized store before the distance and rate stores; the
// same fields are initialised to the same values.
ListenerDirectivity::ListenerDirectivity()
    : mEnabled(false), mInnerDistance(1.0f), mOuterDistance(5.0f), mDistanceRange(4.0f),
      mInnerRate(0.5f), mOuterRate(1.0f), mRateRange(0.5f), mInitialized(true) {
    mCone.setAngle(0.3926991f, 0.7853982f);
}

ListenerDirectivity::~ListenerDirectivity() {}

// NON_MATCHING: the compiler emits the mEnabled store before the mInnerRate store; every field is
// set to the same value.
void ListenerDirectivity::setParams(const Settings& settings) {
    mCone.setAngle(sead::Mathf::deg2rad(settings.mInnerConeAngle),
                   sead::Mathf::deg2rad(settings.mOuterConeAngle));
    mInnerDistance = Meter::toLength(settings.mInnerDistance);
    mOuterDistance = Meter::toLength(settings.mOuterDistance);
    mDistanceRange = mOuterDistance - mInnerDistance;
    mInnerRate = settings.mInnerRate;
    mEnabled = true;
    mOuterRate = settings.mOuterRate;
    mRateRange = mOuterRate - mInnerRate;
}

// NON_MATCHING: the inlined calcDistRateLocal body places the return-mInnerRate block for the
// inner-distance check after the cone computation instead of sharing the rate==0 return block; the
// control flow and result are identical.
f32 ListenerDirectivity::calcDistRate(const sead::Vector3f& position) const {
    if (!mEnabled)
        return 1.0f;

    sead::Vector3f origin;
    mCone.getPosition(&origin);

    return calcDistRateLocal(position - origin);
}

// NON_MATCHING: the compiler keeps the two identical return-mInnerRate tails as separate blocks
// instead of merging them, so the function is 8 bytes longer; the control flow and result are
// identical.
f32 ListenerDirectivity::calcDistRateLocal(const sead::Vector3f& position) const {
    if (!mEnabled)
        return 1.0f;

    if (position.x == 0.0f && position.y == 0.0f && position.z == 0.0f)
        return mInnerRate;

    const f32 distance = position.length();

    if (mInnerDistance >= distance)
        return mInnerRate;

    f32 rate;
    if (mOuterDistance < distance) {
        rate = 1.0f;
    } else {
        rate = (distance - mInnerDistance) / mDistanceRange;
        if (rate == 0.0f)
            return mInnerRate;
    }

    const f32 coneRate = mCone.calcRateOriginShiftPos(position);
    if (coneRate == 0.0f)
        return mInnerRate;

    rate = sead::Mathf::min(rate, coneRate);
    if (rate == 1.0f)
        return mOuterRate;

    return mInnerRate + rate * mRateRange;
}

}  // namespace aal
