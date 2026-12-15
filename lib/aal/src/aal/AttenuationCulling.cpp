#include "aal/AttenuationCulling.h"

#include "aal/AttenuationCullingReader.h"
#include "aal/Curve.h"

namespace aal {

AttenuationCulling::AttenuationCulling(const sead::SafeStringBase<char>& name)
    : mCullingDistance(0.0f), mCullingMargin(0.0f), mPriorityDownEnabled(false), _68(0), _70(0),
      mCullingStartDistance(0.0f) {
    setObjName(name);
}

AttenuationCulling::~AttenuationCulling() {}

void AttenuationCulling::setupFromResourceReader(const AttenuationCullingReader& reader) {
    if (!reader.isValid())
        return;

    f32 distance = reader.getCullingDistance();
    if (distance >= 0.0f) {
        mCullingDistance = distance;
        if (mCullingMargin > distance) {
            mCullingDistance = mCullingMargin;
            distance = mCullingMargin;
        }
        mCullingStartDistance = distance - mCullingMargin;
    }

    const f32 margin = reader.getCullingMergin();
    if (margin >= 0.0f) {
        mCullingMargin = margin;
        f32 clampedDistance = mCullingDistance;
        if (mCullingDistance < margin) {
            mCullingDistance = margin;
            clampedDistance = margin;
        }
        mCullingStartDistance = clampedDistance - margin;
    }

    mPriorityDownEnabled = reader.isPriorityDownEnabled();
}

f32 AttenuationCulling::calcCullingGain(f32 distance, f32 cullingDistance, f32 cullingMargin) {
    if (cullingDistance <= 0.0f)
        return 1.0f;

    if (distance >= cullingDistance)
        return 0.0f;

    if (cullingMargin <= 0.0f)
        return 1.0f;

    const f32 start = cullingDistance - cullingMargin;
    if (distance <= start)
        return 1.0f;

    const f32 gain = 1.0f - (distance - start) / cullingMargin;
    return gain * gain;
}

f32 AttenuationCulling::calcCullingGain(f32 distance, Curve* curve) const {
    if (!curve)
        return calcCullingGain(distance, mCullingDistance, mCullingMargin);

    const f32 start = curve->getCullingStartDistance();
    if (start == 0.0f)
        return calcCullingGain(distance, mCullingDistance, mCullingMargin);

    return calcCullingGain(distance, start + mCullingMargin, mCullingMargin);
}

// NON_MATCHING: the compiler if-converts the two guard returns into conditional selects; the
// logic is identical.
f32 AttenuationCulling::calcCullingGainByCurve(f32 distance, Curve* curve) {
    const f32 start = curve->getCullingStartDistance();
    if (start <= 0.0f)
        return 1.0f;
    if (start > distance)
        return 1.0f;

    return 0.0f;
}

}  // namespace aal
