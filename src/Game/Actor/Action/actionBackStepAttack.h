#pragma once

#include "Game/Actor/Action/actionBackStepBase.h"
#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class BackStepAttack : public BackStepBase {
    SEAD_RTTI_OVERRIDE(BackStepAttack, BackStepBase)
public:
    explicit BackStepAttack(const InitArg& arg);
    ~BackStepAttack() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void playStartAS() override;
    void playLoopAS() override;
    void playPreLandAS() override;
    void playEndAS() override;
    void applyStopRotSpeedRatio() override;

    enum class AttackState : s32 { Inactive = -1, Attacking, SlowingDown };

    /* 0xc8 */ ksys::VFRValue mAttackMoveSpeed{0.0f};
    /* 0xd8 */ act::IgnoreSmallHitDamageCallback mAttackDamageCallback;
    /* 0x100 */ sead::Vector3f mAttackMoveDir{0.0f, 0.0f, 0.0f};
    /* 0x10c */ f32 mAttackMoveDuration{};

    // static_param at offset 0x110
    const int* mWeaponIdx_s{};
    // static_param at offset 0x118
    const float* mMoveDist_s{};
    // static_param at offset 0x120
    const float* mJustAvoidSideDist_s{};
    // static_param at offset 0x128
    const float* mJustAvoidBackDist_s{};
    // static_param at offset 0x130
    const float* mJustAvoidAngle_s{};

    /* 0x138 */ AttackState mAttackState = AttackState::Inactive;
};
KSYS_CHECK_SIZE_NX150(BackStepAttack, 0x140);

}  // namespace uking::action
