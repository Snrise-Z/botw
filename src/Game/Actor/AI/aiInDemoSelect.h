#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class InDemoSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(InDemoSelect, ksys::act::ai::Ai)
public:
    explicit InDemoSelect(const InitArg& arg);
    ~InDemoSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

protected:
    /// Picks a random delay between the min and max delay and arms the countdown timer.
    void resetTimer(s32 min, s32 max);

    // static_param at offset 0x38
    const int* mDemoRetDelayMax_s{};
    // static_param at offset 0x40
    const bool* mOtherDemoNoRun_s{};
    // static_param at offset 0x48
    const bool* mForceChangeDemo_s{};
    // static_param at offset 0x50
    sead::SafeString mDemoFile_s{};
    // static_param at offset 0x60
    sead::SafeString mDemoEntryPoint_s{};
    // 0x70
    f32 mTimer{};
    // 0x74
    s32 mRetDelayMin{};
    // 0x78
    s32 mRetDelayMax{};
    // 0x7c
    bool mTimerStarted{};
};
KSYS_CHECK_SIZE_NX150(InDemoSelect, 0x80);

}  // namespace uking::ai
