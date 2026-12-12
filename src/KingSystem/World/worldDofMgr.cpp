#include "KingSystem/World/worldDofMgr.h"

namespace ksys::world {

// NON_MATCHING: the compiler combines adjacent field initialisations into different write widths
// than the original (some float pairs are written as a single wide value here and split there);
// the initialised values and behaviour are identical.
DofMgr::DofMgr() {
    reset();
    initParams();
}

DofMgr::~DofMgr() = default;

void DofMgr::initParams() {
    mDefaultDist.init(3000.0f, "DefaultDist", "", &mDofMgrParamObj);
    mDefaultF.init(22.0f, "DefaultF", "", &mDofMgrParamObj);
    mDefaultBlur.init(0.7f, "DefaultBlur", "", &mDofMgrParamObj);
    mRemainsDist.init(3000.0f, "RemainsDist", "", &mDofMgrParamObj);
    mRemainsF.init(22.0f, "RemainsF", "", &mDofMgrParamObj);
    mRemainsBlur.init(0.7f, "RemainsBlur", "", &mDofMgrParamObj);
    mLockOnF.init(2.5f, "LockOnF", "", &mDofMgrParamObj);
    mLockOnBlur.init(1.0f, "LockOnBlur", "", &mDofMgrParamObj);
}

// NON_MATCHING: same codegen difference as DofMgr(); the compiler's grouping of adjacent field
// writes differs, but every field is initialised to the same value.
void DofMgr::reset() {
    mDefaultDofTimer = 0;
    mDefaultDofDist = 100.0f;
    mDefaultDofF = 30.0f;
    mDefaultDofBlur = 2.0f;

    mFocusDist = 100.0f;

    mLockOnBlurFactor = 1.0f;
    mUseDefaultDof = false;
    mIndirectEnable = false;
    mIsLockOnFocus = false;
    mFocusDistLerp = 0.0f;
    mFocusDistLerpStep = 0.0f;
    mPrevLockOnBlur = 0.0f;
    mRandomOffset = 0.0f;
    mDepthNear = 30.0f;
    mDepthFar = 300.0f;
    mIndirectRotateCoef = 0.002f;
    mRandomScaleA = 0.001f;
    mRandomScaleB = 0.004f;
    mBlurAmplitude = 0.7f;
    mIndirectTextureScale.x = 8.0f;
    mIndirectTextureScale.y = 8.0f;
    mIndirectTextureTrans = {};
    mCurrentDist = 0.0f;
    mCurrentFovy = 0.0f;
    mCurrentF = 0.0f;
    mLockOnDepthNear = 30.0f;
    mLockOnBlurDefault = 1.5f;
}

}  // namespace ksys::world
