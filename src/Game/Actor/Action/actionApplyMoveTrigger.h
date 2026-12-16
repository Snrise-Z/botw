#pragma once

#include "Game/Actor/actMoveTrigger.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ApplyMoveTrigger : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ApplyMoveTrigger, ksys::act::ai::Action)
public:
    explicit ApplyMoveTrigger(const InitArg& arg);
    ~ApplyMoveTrigger() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const bool* mIsOnDebugDraw_s{};
    // map_unit_param at offset 0x28
    const int* mTriggerType_m{};
    // map_unit_param at offset 0x30
    const int* mForceType_m{};
    // map_unit_param at offset 0x38
    const float* mApplyForceValue_m{};
    /// Payload of the force request message that is sent to the linked objects.
    // 0x40
    uking::act::MoveTrigger mTrigger;
    /// Whether the force request message was sent at least once.
    // 0x60
    bool mIsTriggered;
};
KSYS_CHECK_SIZE_NX150(ApplyMoveTrigger, 0x68);

}  // namespace uking::action
