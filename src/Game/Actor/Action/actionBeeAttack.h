#pragma once

#include "Game/Actor/Action/actionFlyMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BeeAttack : public FlyMoveBase {
    SEAD_RTTI_OVERRIDE(BeeAttack, FlyMoveBase)
public:
    explicit BeeAttack(const InitArg& arg);
    ~BeeAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void getTargetPosWithHeightOffset(sead::Vector3f* out) override;

    // static_param at offset 0xc0
    const float* mThroughDist_s{};
    /// The point the bee flies to: the target position pushed out by ThroughDist along the
    /// direction from the actor to the target.
    // 0xc8
    sead::Vector3f mAttackPos{};
};
KSYS_CHECK_SIZE_NX150(BeeAttack, 0xd8);

}  // namespace uking::action
