#pragma once

#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LynelCloseBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(LynelCloseBattle, EnemyBattle)
public:
    explicit LynelCloseBattle(const InitArg& arg);
    ~LynelCloseBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;
    bool isFinished() const override;
    bool isFailed() const override;

    void changeToInitialState(ksys::act::ai::InlineParamPack* params) override;

protected:
    /// Returns whether the Lynel's enemy target is behind it, based on the "BackAngle" static
    /// parameter and the actor's horizontal facing direction.
    bool isTargetBehind() const;

    /// Values of the "BackAngleAction" static parameter; they select what the Lynel does when its
    /// target is behind it and it is currently preparing for battle.
    static constexpr s32 cBackAngleActionNone = 0;
    static constexpr s32 cBackAngleActionFail = 1;
    static constexpr s32 cBackAngleActionAttack = 2;

    /// Flag bit of the "LynelAIFlags" AI tree variable; set while the Lynel is in a close battle.
    static constexpr s32 cFlagCloseBattle = 0x800;

    // static_param at offset 0x90
    const int* mBackAngleAction_s{};
    // static_param at offset 0x98
    const float* mBackAngle_s{};
    // aitree_variable at offset 0xa0
    int* mLynelAIFlags_a{};
};
KSYS_CHECK_SIZE_NX150(LynelCloseBattle, 0xa8);

}  // namespace uking::ai
