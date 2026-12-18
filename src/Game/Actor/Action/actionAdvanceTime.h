#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class AdvanceTime : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AdvanceTime, ksys::act::ai::Action)
public:
    explicit AdvanceTime(const InitArg& arg);
    ~AdvanceTime() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mDestTime_d{};
    // dynamic_param at offset 0x28
    int* mDirectTime_d{};
    // dynamic_param at offset 0x30
    int* mPassTime_d{};
    // dynamic_param at offset 0x38
    bool* mActReset_d{};
    // 0x40: set once the reset requested by this action has been started.
    bool mIsResetting = false;
};
KSYS_CHECK_SIZE_NX150(AdvanceTime, 0x48);

}  // namespace uking::action

/// This helper does nothing in release builds.
/// TODO: the original name is unknown; it is only called by AdvanceTime::enter_.
extern "C" void nullsub_4329();
