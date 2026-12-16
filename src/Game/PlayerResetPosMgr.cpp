#include "Game/PlayerResetPosMgr.h"

namespace uking {

// NON_MATCHING: only instruction scheduling differs. The compiler zeroes mCurrentResetPos after
// the memset of the reset position storage instead of before it, which also makes it keep one
// more callee-saved register alive across the memset call.
SEAD_SINGLETON_DISPOSER_IMPL(PlayerResetPosMgr)

bool PlayerResetPosMgr::isNotResetting() const {
    return mState == State::Idle;
}

void PlayerResetPosMgr::addResetPos(const sead::Vector3f& pos, f32 angle) {
    mResetPosLock.lock();

    if (mResetPosCount < 0x40) {
        ResetPos& reset_pos = mResetPositions[mResetPosCount];
        reset_pos.position = pos;
        reset_pos.angle = angle;
        ++mResetPosCount;
    }

    mResetPosLock.unlock();
}

// NON_MATCHING: the compiler copies the owner argument into its callee-saved register in a
// different order relative to the copy of the angle argument; the logic is identical.
void PlayerResetPosMgr::setResetPos(const sead::Vector3f& pos, ksys::act::Actor* owner, f32 angle) {
    mResetPosLock.lock();

    mResetPosOwner = owner;
    mHasCurrentResetPos = true;
    mCurrentResetPos.position = pos;
    mCurrentResetPos.angle = angle;

    mResetPosLock.unlock();
}

void PlayerResetPosMgr::clearResetPosIfOwner(ksys::act::Actor* owner) {
    mResetPosLock.lock();

    if (mResetPosOwner == owner)
        mHasCurrentResetPos = false;

    mResetPosLock.unlock();
}

void PlayerResetPosMgr::clearResetPos() {
    mResetPosLock.lock();

    if (!mResetPosOwner)
        mHasCurrentResetPos = false;

    mResetPosLock.unlock();

    mResetPosCount = 0;
}

}  // namespace uking
