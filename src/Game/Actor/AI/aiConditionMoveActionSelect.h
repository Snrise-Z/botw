#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ConditionMoveActionSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ConditionMoveActionSelect, ksys::act::ai::Ai)
public:
    explicit ConditionMoveActionSelect(const InitArg& arg);
    ~ConditionMoveActionSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    void changeToConditionSuccessChild();
    void changeToConditionFailureChild();

    // static_param at offset 0x38
    const bool* mCheckLineReachable_s{};
    // dynamic_param at offset 0x40
    float* mDistanceKept_d{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x50
    ksys::act::BaseProcLink* mTargetActor_d{};
    // Set once the success child has failed, to prevent switching back to it.
    bool mIsConditionFailed{};  // 0x58
};
KSYS_CHECK_SIZE_NX150(ConditionMoveActionSelect, 0x60);

}  // namespace uking::ai
