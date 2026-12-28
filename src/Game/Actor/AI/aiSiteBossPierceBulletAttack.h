#pragma once

#include "Game/Actor/AI/aiSiteBossShootNormalArrowRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SiteBossPierceBulletAttack : public SiteBossShootNormalArrowRoot {
    SEAD_RTTI_OVERRIDE(SiteBossPierceBulletAttack, SiteBossShootNormalArrowRoot)
public:
    explicit SiteBossPierceBulletAttack(const InitArg& arg);
    ~SiteBossPierceBulletAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;

protected:
    bool isHoldTimeOver() override;
    void changeToShootArrow() override;
    void onStartHold() override;
    void onHoldTimerEnd() override;
    void onShootArrow() override;
    s32 getAtAttr() override;
    void registerCreatedArrow(ksys::act::Actor* actor, s32 index) override;
};

}  // namespace uking::ai
