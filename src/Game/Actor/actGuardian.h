#pragma once

#include <math/seadVector.h>

#include "Game/Actor/actEnemy.h"

namespace ksys::res {
class GParamListObjectGuardian;
}

namespace uking::act {

/// A Guardian (Decayed, Stalker or Skywatcher). Only the members used by the Guardian actions
/// have been modelled so far.
class Guardian : public Enemy {
    SEAD_RTTI_OVERRIDE(Guardian, Enemy)
public:
    /// The movement state that GuardianMoveDirCalc::calcMoveDir and the Guardian actions fill in.
    /// Only the fields used by the actions have been modelled.
    class MoveCtl {
    public:
        sead::Vector3f mDir;            // 0x00
        sead::Vector3f mDir2;           // 0x0c
        f32 mDist;                      // 0x18
        sead::Vector3f mCurrentPos;     // 0x1c
        u8 _28[0xc];                    // 0x28
        sead::Vector3f mRightDir;       // 0x34
        sead::Vector3f mUpDir;          // 0x40
        u8 _4c[0x6c];                   // 0x4c
        sead::Vector3f mSavedRightDir;  // 0xb8
        u8 _c4[0x18];                   // 0xc4
    };

    /// Switches the Guardian to the given mode. Resets the mode timer.
    void setMode(s32 mode);
};

/// Returns the Guardian section of the actor's general parameter list.
ksys::res::GParamListObjectGuardian* getGParamListObjectGuardian(Guardian* guardian);

}  // namespace uking::act
