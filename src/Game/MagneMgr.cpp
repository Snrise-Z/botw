#include "Game/MagneMgr.h"

namespace uking {

MessageReceiverMagneFollowRatio::MessageReceiverMagneFollowRatio() {
    mFollowRatio = 1.0f;
}

MessageReceiverMagneFollowRatio::~MessageReceiverMagneFollowRatio() = default;

// NON_MATCHING: clang coalesces the final slot's stores into one paired store and reuses a
// combined constant, so the stores for the last slot are merged; all values are identical.
MagneMgr::GrabState::GrabState()
    : mEntries{{0, 0.0f}, {0, 0.0f}, {0, 0.0f}, {0, 0.0f}}, mVec1(sead::Vector3f::zero),
      mRotationXY{0.0f, 0.0f}, mVec2(sead::Vector3f::zero), mRotationScale(1.0f) {
    for (s32 i = 0; i < 16; ++i) {
        mSlots[i].mTimer = 0.0f;
        mSlots[i].mScaleX = 1.0f;
        mSlots[i].mScaleY = 1.0f;
    }
    mRotationZ = 0.0f;
}

MagneMgr::MagneMgr() {
    mIsGrabbing[0] = false;
    mIsGrabbing[1] = false;
    mGrabCancelRequested[0] = false;
    mGrabCancelRequested[1] = false;
    mGrabForceOffRequested[0] = false;
    mGrabForceOffRequested[1] = false;
    mMagneForcePos[0] = sead::Vector3f::zero;
    mMagneForcePos[1] = sead::Vector3f::zero;
    mMagneForceRadius[0] = 0.0f;
    mMagneForceRadius[1] = 0.0f;
    mMagneForceDamp = 0.1f;
    mMagneForceVelRate = 0.7f;
}
MagneMgr::~MagneMgr() = default;

// NON_MATCHING: the macro-generated createInstance initialises the vector/ratio block both in the
// member initialisers and in this constructor body like the original, but clang orders and
// coalesces those stores differently; all values are identical.
SEAD_SINGLETON_DISPOSER_IMPL(MagneMgr)

}  // namespace uking
