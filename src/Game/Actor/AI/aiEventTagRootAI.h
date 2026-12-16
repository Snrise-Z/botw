#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EventTagRootAI : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EventTagRootAI, ksys::act::ai::Ai)
public:
    explicit EventTagRootAI(const InitArg& arg);
    ~EventTagRootAI() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

private:
    /// Advances the event state machine used to launch this actor's event flow.
    /// Kept out of line so that calc_ matches the original code shape.
    [[gnu::noinline]] void updateEventState();
    /// Tries to launch the configured event flow, returning the next event state.
    s32 callEvent();
    /// Returns false for the hardcoded event flows whose events must not be launched.
    bool returnFalseIfDemo021_0_008_2_008_4();

    // 0x38
    s32 mPrevEventState = 0;
    // 0x3c
    s32 mEventState = 0;
    // 0x40
    s32 mEventStateTimer = 0;
    // map_unit_param at offset 0x48
    const bool* mLaunchEventByOnSignal_m{};
    // map_unit_param at offset 0x50
    const bool* mLaunchEventByOffSignal_m{};
    // map_unit_param at offset 0x58
    const bool* mIsEndlessEvent_m{};
    // map_unit_param at offset 0x60
    sead::SafeString mEventFlowName_m{};
    // map_unit_param at offset 0x70
    sead::SafeString mEventFlowEntryName_m{};
    // 0x80
    bool mLastBasicSig = false;
};
KSYS_CHECK_SIZE_NX150(EventTagRootAI, 0x88);

}  // namespace uking::ai
