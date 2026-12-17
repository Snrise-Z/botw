#pragma once

#include "Game/Actor/Action/actionForkWeaponAttack.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class LynelSpinAttack : public ForkWeaponAttack {
    SEAD_RTTI_OVERRIDE(LynelSpinAttack, ForkWeaponAttack)
public:
    explicit LynelSpinAttack(const InitArg& arg);
    ~LynelSpinAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// The phases of the spin attack: the start AS, the looping spin AS and the end AS.
    enum class State : s32 {
        Start = 0,
        Loop = 1,
        End = 2,
    };

    /// Where the target is relative to the actor's front direction, which is rotated by the
    /// loop end angle.
    enum class TargetSide : s32 {
        None = 0,
        Left = 1,
        Right = 2,
        Behind = 3,
    };

    // static_param at offset 0x78
    const int* mMinLoopTime_s{};
    // static_param at offset 0x80
    const float* mLoopEndAngle_s{};
    // static_param at offset 0x88
    sead::SafeString mStartASName_s{};
    // static_param at offset 0x98
    sead::SafeString mLoopASName_s{};
    // static_param at offset 0xa8
    sead::SafeString mEndASName_s{};
    // dynamic_param at offset 0xb8
    sead::Vector3f* mTargetPos_d{};
    // 0xc0: counts down the minimum time the spin is looped before the target is checked again.
    ksys::Timer mTimer;
    // 0xcc
    State mState{};
    // 0xd0: the side the target was on during the previous spin; a change of side ends the spin.
    TargetSide mSide{};
};
KSYS_CHECK_SIZE_NX150(LynelSpinAttack, 0xd8);

}  // namespace uking::action
