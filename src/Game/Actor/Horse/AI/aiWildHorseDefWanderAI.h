#pragma once

#include "Game/Actor/Horse/actWildHorseMgr.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class WildHorseDefWanderAI : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WildHorseDefWanderAI, ksys::act::ai::Ai)
public:
    explicit WildHorseDefWanderAI(const InitArg& arg);
    ~WildHorseDefWanderAI() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Picks a new wait time between mMinWaitTime_s and mMaxWaitTime_s.
    void updateWaitTime();

    /// Switches to the wait action, releasing the movement slot if one was held.
    void beginWait(uking::act::WildHorseMgr* mgr);

    /// Switches to the move action.
    void beginMove();

    // static_param at offset 0x38
    const float* mChangeWaitRate_s{};
    // static_param at offset 0x40
    const float* mMaxWaitTime_s{};
    // static_param at offset 0x48
    const float* mMinWaitTime_s{};
    // 0x50
    f32 mWaitTime{};
    // 0x54
    uking::act::WildHorseMgr::Entry mEntry{};
    // 0x56
    s8 mState{};
};
KSYS_CHECK_SIZE_NX150(WildHorseDefWanderAI, 0x58);

}  // namespace uking::ai
