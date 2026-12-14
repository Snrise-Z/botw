#pragma once

#include "Game/Actor/Action/actionDie.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DieHomeRun : public Die {
    SEAD_RTTI_OVERRIDE(DieHomeRun, Die)
public:
    explicit DieHomeRun(const InitArg& arg);
    ~DieHomeRun() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x160
    const float* mToStarHeight_s{};
    // static_param at offset 0x168
    const float* mFallHeight_s{};
    // 0x170: the position the actor started from
    sead::Vector3f mStartPos = sead::Vector3f::zero;
    // 0x17c: counts down until the actor is allowed to finish
    f32 mTimer{};
};

}  // namespace uking::action
