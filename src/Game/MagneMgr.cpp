#include "Game/MagneMgr.h"

namespace uking {

MessageReceiverMagneFollowRatio::MessageReceiverMagneFollowRatio() {
    mPayloadFloat = 1.0f;
}

MessageReceiverMagneFollowRatio::~MessageReceiverMagneFollowRatio() = default;

// NON_MATCHING: clang coalesces the final slot's stores into one paired store and reuses a
// combined constant, so the stores for the last slot are merged; all values are identical.
MagneMgr::GrabState::GrabState()
    : mEntries{{0, 0.0f}, {0, 0.0f}, {0, 0.0f}, {0, 0.0f}}, mVec1(sead::Vector3f::zero),
      _184{0.0f, 0.0f}, mVec2(sead::Vector3f::zero), _1c0(1.0f) {
    for (s32 i = 0; i < 16; ++i) {
        mSlots[i]._0 = 0.0f;
        mSlots[i]._4 = 1.0f;
        mSlots[i]._8 = 1.0f;
    }
    _1bc = 0.0f;
}

MagneMgr::~MagneMgr() = default;

MagneMgr* MagneMgr::sInstance = nullptr;
MagneMgr::SingletonDisposer_* MagneMgr::SingletonDisposer_::sStaticDisposer = nullptr;

MagneMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~MagneMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking
