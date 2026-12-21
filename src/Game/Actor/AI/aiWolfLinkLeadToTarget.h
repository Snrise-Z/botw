#pragma once

#include "Game/Actor/AI/aiLeadToTarget.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::act {
class WolfLink;
}

namespace uking::ai {

class WolfLinkLeadToTarget : public LeadToTarget {
    SEAD_RTTI_OVERRIDE(WolfLinkLeadToTarget, LeadToTarget)
public:
    explicit WolfLinkLeadToTarget(const InitArg& arg);
    ~WolfLinkLeadToTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // 0x98
    uking::act::WolfLink* mWolfLink{};
    /// Set while the give-up timer (timer 13) has been started for the standby child.
    // 0xa0
    bool mIsGiveUpTimerRunning{};
};
KSYS_CHECK_SIZE_NX150(WolfLinkLeadToTarget, 0xa8);

}  // namespace uking::ai
