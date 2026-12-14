#include "KingSystem/Graphics/gfxShadowCascadeCtrl.h"

namespace ksys::gfx {

// NON_MATCHING: the same fields are set to the same values, but clang merges the adjacent stores
// of mFarExtend and mMaxCascadeLimit into one pair store, schedules the store of mCascadeIndex
// differently and materialises the constants in a different order (instruction scheduling only).
ShadowCascadeCtrl::ShadowCascadeCtrl() {
    mDistanceParams[0] = 300.0f;
    mDistanceParams[1] = 200.0f;
    mDistanceParams[2] = 100.0f;
    mDistanceParams[3] = 60.0f;
    mDistanceParams[4] = 100.0f;
    mDistanceParams[5] = 1.0f;

    mShadowMapSizeOverride.set(1600, 1600);
    mFocusDist = 10.0f;
    mFarExtendRequest = 0;
    mFarExtend = 0.0f;
    mMaxCascadeLimit = 3;

    for (auto& cascade : mCascades)
        cascade.setUndef();

    mCascadeIndex = 0;
    mActiveCascadeCount = 3;

    mSplitParams[0] = 1.0f;
    mSplitParams[1] = 1.0f;
    mSplitParams[2] = 4.0f;
    mSplitParams[3] = 10.0f;
    mSplitParams[4] = 10.0f;
    mSplitParams[5] = 10.0f;
    mSplitParams[6] = 0.5f;
    mSplitParams[7] = 1.0f;
    mSplitParams[8] = 15.0f;
    mSplitParams[9] = 0.25f;
    mSplitParams[10] = -100.0f;
    mSplitParams[11] = 2.5f;

    mShadowBias = 0.05f;
    mManualNear = 1.0f;
    mManualFar = 10000.0f;
}

ShadowCascadeCtrl::~ShadowCascadeCtrl() = default;

}  // namespace ksys::gfx
