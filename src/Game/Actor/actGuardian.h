#pragma once

#include <math/seadVector.h>

#include "Game/Actor/actEnemy.h"

namespace uking::act {

/// A Guardian (Decayed, Stalker or Skywatcher). Only the members used by the Guardian actions
/// have been modelled so far.
class Guardian : public Enemy {
    SEAD_RTTI_OVERRIDE(Guardian, Enemy)
public:
    /// The movement state that GuardianMoveDirCalc::calcMoveDir and the Guardian actions fill in.
    /// Only the direction/distance fields read by the actions are modelled.
    class MoveCtl {
    public:
        sead::Vector3f mDir;   // 0x00
        sead::Vector3f mDir2;  // 0x0c
        f32 mDist;             // 0x18
        u8 _1c[0xa8];          // 0x1c
    };

    /// Switches the Guardian to the given mode. Resets the mode timer.
    void setMode(s32 mode);
};

}  // namespace uking::act
