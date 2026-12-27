#pragma once

#include "Game/Actor/Action/actionRemainsWaterBulletWait.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Effect/eftXLinkEffect.h"

namespace uking::action {

class RemainsWaterBulletRevive : public RemainsWaterBulletWait {
    SEAD_RTTI_OVERRIDE(RemainsWaterBulletRevive, RemainsWaterBulletWait)
public:
    explicit RemainsWaterBulletRevive(const InitArg& arg);
    ~RemainsWaterBulletRevive() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isFinished() const override;

protected:
    void calc_() override;

    void makeMtxFacingTargetPos(sead::Matrix34f* mtx) const;

    // static_param at offset 0xa8
    sead::SafeString mXLinkKey_s{};
    // dynamic_param at offset 0xb8
    sead::Vector3f* mTargetPos_d{};

    eft::Effect mReviveEffect;
};
KSYS_CHECK_SIZE_NX150(RemainsWaterBulletRevive, 0xe0);

}  // namespace uking::action
