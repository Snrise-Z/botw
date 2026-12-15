#include "aal/SpatialCalculator.h"

namespace aal {

// NON_MATCHING: the compiler emits the same member stores in a different order.
void SpatialCalculator::Setting::initialize() {
    mFlags = 0xd;
    mAreaActiveFlags = 0xffff;
    mMatrix = nullptr;
    mVelocity = nullptr;
    mAttenuator = nullptr;
    mUserParam = 0;
    mDopplerFactor = 0.0f;
    mSoundSourceSize = 0.0f;
    mShape = nullptr;
}

}  // namespace aal
