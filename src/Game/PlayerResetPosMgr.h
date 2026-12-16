#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <thread/seadSpinLock.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking {

/// Manages the positions the player is reset to (e.g. after falling out of the world).
class PlayerResetPosMgr {
    SEAD_SINGLETON_DISPOSER(PlayerResetPosMgr)

public:
    PlayerResetPosMgr() = default;

    /// Stores the position and Y angle the player should be reset to, and records @a owner as
    /// the owner of the reset position.
    void setResetPos(const sead::Vector3f& pos, ksys::act::Actor* owner, f32 angle);
    /// Clears the stored reset position if it is owned by @a owner.
    void clearResetPosIfOwner(ksys::act::Actor* owner);

private:
    struct ResetPos {
        f32 x;  // 0x0
        f32 y;  // 0x4
        f32 z;  // 0x8
        f32 w;  // 0xc
    };

    s32 mResetPosCount = 0;               // 0x20
    ResetPos mResetPositions[0x40] = {};  // 0x24

    ksys::act::Actor* mOwner = nullptr;  // 0x428
    u8 _430 = 0;                         // 0x430
    ResetPos mCurrentResetPos = {};      // 0x434

    sead::SpinLock mResetPosLock;  // 0x448
    u32 mState = 0;                // 0x458
    sead::Vector3f _45c;           // 0x45c
    sead::Vector3f _468;           // 0x468
};
KSYS_CHECK_SIZE_NX150(PlayerResetPosMgr, 0x478);

}  // namespace uking
