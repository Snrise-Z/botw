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

MagneMgr::MagneMgr() {
    _d8 = 0;
    _fc = 0.0f;
    _dc = 0.0f;
    _e0 = 0.0f;
    _e4 = 0.0f;
    _e8 = 0.0f;
    _ec = 0.0f;
    _f0 = 0.0f;
    _f4 = 0.0f;
    _f8 = 0.0f;
    _124 = 0.1f;
    _128 = 0.7f;
}
MagneMgr::~MagneMgr() = default;

// NON_MATCHING: the macro-generated createInstance initialises the vector/ratio block both in the
// member initialisers and in this constructor body like the original, but clang orders and
// coalesces those stores differently; all values are identical.
SEAD_SINGLETON_DISPOSER_IMPL(MagneMgr)

}  // namespace uking
