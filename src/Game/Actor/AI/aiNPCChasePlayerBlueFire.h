#pragma once

#include "Game/Actor/actActorTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NPCChasePlayerBlueFire : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NPCChasePlayerBlueFire, ksys::act::ai::Ai)
public:
    explicit NPCChasePlayerBlueFire(const InitArg& arg);
    ~NPCChasePlayerBlueFire() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Whether a player the actor is aware of is nearby, holds a fire weapon and stands inside a
    /// non-auto-placement area with shallow water.
    bool checkNearbyPlayerChaseConditions();
    void changeToChaseChild();
    void changeToApproachWaitChild();
    void changeToLostSightChild();

    // static_param at offset 0x38
    const int* mLostTimer_s{};
    // static_param at offset 0x40
    const float* mNearDist_s{};
    // static_param at offset 0x48
    const float* mLeaveDist_s{};
    // static_param at offset 0x50
    const float* mLostDist_s{};
    // 0x58
    ActorTimer mTimer;
};
KSYS_CHECK_SIZE_NX150(NPCChasePlayerBlueFire, 0x70);

}  // namespace uking::ai
