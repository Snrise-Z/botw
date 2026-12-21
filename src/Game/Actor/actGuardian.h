#pragma once

#include <math/seadVector.h>

#include "Game/Actor/actEnemy.h"

namespace ksys::res {
class GParamListObjectGuardian;
}

namespace uking::act {

class GuardianMoveBase;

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

private:
    /// The remaining Guardian members are not modelled yet; the offsets are only needed so that
    /// mMode/mModeTimer land where the Guardian actions expect them.
    /* 0x14c8 */ u32 _14c8;
    /* 0x14cc */ u16 _14cc;
    /* 0x14ce */ u8 _14ce;
    /* 0x14cf */ u8 _14cf;
    /* 0x14d0 */ u64 _14d0;

public:
    /// The mode the Guardian is currently in. Set by Guardian::setMode and read by the Guardian
    /// actions. mModeTimer is reset whenever the mode changes.
    /* 0x14d8 */ s32 mMode;
    /* 0x14dc */ f32 mModeTimer;

private:
    /* 0x14e0 */ u64 _14e0;
    /* 0x14e8 */ u64 _14e8;
    /* 0x14f0 */ f32 _14f0;
    /* 0x14f4 */ u32 _14f4;
    /* 0x14f8 */ u8 _14f8[0x15b0 - 0x14f8];

public:
    /// The movement controller that the Guardian actions use to move the Guardian.
    /* 0x15b0 */ GuardianMoveBase* mMoveController = nullptr;

private:
    /* 0x15b8 */ u8 _15b8[0x18fc - 0x15b8];

public:
    /// Squared distance between the chase target's position and the Guardian's home position.
    /// Filled in by Guardian::updateHomeAndTargetDistSq.
    /* 0x18fc */ f32 mTargetToHomeDistSq;

private:
    /* 0x1900 */ u8 _1900[0x1950 - 0x1900];
};
KSYS_CHECK_SIZE_NX150(Guardian, 0x1950);

/// Returns the Guardian section of the actor's general parameter list.
ksys::res::GParamListObjectGuardian* getGParamListObjectGuardian(Guardian* guardian);

}  // namespace uking::act
