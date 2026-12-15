#pragma once

#include "Game/Actor/actVacuumShoot.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkVacuumShootToTarget : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkVacuumShootToTarget, ksys::act::ai::Action)
public:
    explicit ForkVacuumShootToTarget(const InitArg& arg);
    ~ForkVacuumShootToTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void shootBullet() { uking::act::shootVacuumedActorAtPredictedTarget(&mVacuumShoot); }

    // 0x20
    uking::act::VacuumShoot mVacuumShoot;
    // static_param at offset 0xc8
    const bool* mIsReuseBullet_s{};
};

}  // namespace uking::action
