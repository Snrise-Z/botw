#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GolemNoticeWorry : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GolemNoticeWorry, ksys::act::ai::Ai)
public:
    explicit GolemNoticeWorry(const InitArg& arg);
    ~GolemNoticeWorry() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// @return whether the actor is still tracking a source that matches the target actor.
    bool isTargetKnown() const;

    // static_param at offset 0x38
    const float* mTurnStartAngle_s{};
    // dynamic_param at offset 0x40
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x48
    ksys::act::BaseProcLink* mTargetActor_d{};
};
KSYS_CHECK_SIZE_NX150(GolemNoticeWorry, 0x50);

}  // namespace uking::ai
