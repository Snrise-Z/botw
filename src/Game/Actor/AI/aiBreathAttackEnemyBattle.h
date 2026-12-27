#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {
class ActorInstParams;
}

namespace uking::ai {

class BreathAttackEnemyBattle;

/// Adds the explosion parameters (attack power, scale time, range, scale) of @a ai to @a params.
void addExplosionInstParams(BreathAttackEnemyBattle* ai, uking::act::ActorInstParams* params);

class BreathAttackEnemyBattle : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BreathAttackEnemyBattle, ksys::act::ai::Ai)
public:
    explicit BreathAttackEnemyBattle(const InitArg& arg);
    ~BreathAttackEnemyBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    virtual ksys::act::BaseProcLink& getTargetLink();
    virtual const sead::Vector3f& getTargetPos();
    virtual const sead::SafeString* getBreathName();
    virtual void changeToAttack();
    virtual bool isNoAttackTimeOverMaybe();
    virtual bool canStartAttack();
    virtual bool isTargetInAttackAngle();
    virtual void prepareAttack();
    virtual void createBreathActor();
    virtual void updateBreathActorCreation();
    virtual bool isBreathActorReady();

    void changeToBattlePrepare();
    void getTargetActorPos(sead::Vector3f* pos);
    void setRandomAttackInterval();
    void setAttackInterval(s32 seconds);

protected:
    friend void addExplosionInstParams(BreathAttackEnemyBattle* ai,
                                       uking::act::ActorInstParams* params);

    // static_param at offset 0x38
    const int* mEnlargeTime_s{};
    // static_param at offset 0x40
    const float* mAttackAngle_s{};
    // static_param at offset 0x48
    const float* mAttackRatio_s{};
    // static_param at offset 0x50
    const float* mBreathSize_s{};
    // static_param at offset 0x58
    const float* mAttackIntervalIntensity_s{};
    // static_param at offset 0x60
    const int* mGlobalNoAtkTime_s{};
    // static_param at offset 0x68
    const bool* mIsEndAfterAttack_s{};
    // static_param at offset 0x70
    const bool* mIsDeleteBreath_s{};
    // static_param at offset 0x78
    const bool* mIsUpdateNoticeState_s{};
    // static_param at offset 0x80
    sead::SafeString mBreathName_s{};
    // 0x90
    ksys::act::BaseProcHandle mBreathHandle;
    // 0xa0
    ksys::act::BaseProcLink mBreathActorLink;
};
KSYS_CHECK_SIZE_NX150(BreathAttackEnemyBattle, 0xb0);

}  // namespace uking::ai
