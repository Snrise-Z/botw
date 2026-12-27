#pragma once

#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class AnimalEatAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AnimalEatAction, ksys::act::ai::Action)
public:
    explicit AnimalEatAction(const InitArg& arg);
    ~AnimalEatAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Applies the effect of eating the linked target actor.
    virtual bool applyEatEffect();

    // static_param at offset 0x20
    const float* mMinFramesPlayWaitAS_s{};
    // dynamic_param at offset 0x28
    ksys::act::BaseProcLink* mTargetActor_d{};

private:
    SEAD_ENUM(EatFlag, ASRequested, AteTarget, Waiting)

    /* 0x30 */ sead::BitFlag8 mEatFlags{};
    /* 0x34 */ ksys::Timer mWaitTimer{0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(AnimalEatAction, 0x40);

}  // namespace uking::action
