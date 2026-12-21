#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyBattle : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyBattle, ksys::act::ai::Ai)
public:
    explicit EnemyBattle(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

    virtual void changeToInitialState(ksys::act::ai::InlineParamPack* params);
    virtual ksys::act::BaseProcLink* getTargetLink();
    virtual void getTargetPos(sead::Vector3f* pos);
    virtual void changeToBattlePrepare();
    virtual void changeToBattleAttack();
    virtual bool canAttack();
    virtual bool isTargetInAttackAngle();
    virtual bool isReadyToAttack();
    virtual bool shouldWaitBeforeAttack();
    virtual void setAttackParams(ksys::act::ai::InlineParamPack* params);

    bool tryStartGlobalNoAtkTime();
    void resetAttackIntervalTimer();

    /// Returns whether the actor's enemy target is currently in a large-damage state.
    /// The body (0x7100381e7c) has not been decompiled yet; only its signature is known.
    bool isTargetInLargeDamage();

    /// Resets the actor's global no-attack timer to @a seconds. Negative values are ignored.
    void setAttackInterval(s32 seconds);

protected:
    // static_param at offset 0x38
    const int* mRetFrmGrdAtkTimer_s{};
    // static_param at offset 0x40
    const int* mRetFrmGrdAtkPrcTimer_s{};
    // static_param at offset 0x48
    const int* mRetFrmDmgAtkTimer_s{};
    // static_param at offset 0x50
    const int* mGlobalNoAtkTime_s{};
    // static_param at offset 0x58
    const int* mGlobalNoAtkTimeRnd_s{};
    // static_param at offset 0x60
    const float* mAttackAngle_s{};
    // static_param at offset 0x68
    const float* mAttackIntervalIntensity_s{};
    // static_param at offset 0x70
    const float* mDisplayCheckRadius_s{};
    // static_param at offset 0x78
    const bool* mIsUpdateNoticeState_s{};
    // static_param at offset 0x80
    const bool* mIsCheckLineReachable_s{};
    // 0x88
    bool mIsAttacking{};
};
KSYS_CHECK_SIZE_NX150(EnemyBattle, 0x90);

}  // namespace uking::ai
