#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NPCStartTurnToPlayer : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCStartTurnToPlayer, ksys::act::ai::Action)
public:
    explicit NPCStartTurnToPlayer(const InitArg& arg);
    ~NPCStartTurnToPlayer() override;

    bool init_(sead::Heap* heap) override;
    void loadParams_() override;

protected:
    bool oneShot_() override;

    // dynamic_param at offset 0x20
    float* mTurnRange_d{};

    /// Half of the turn range, sent to the actor with the "start turning" message.
    float mValue{};  // 0x28
};
KSYS_CHECK_SIZE_NX150(NPCStartTurnToPlayer, 0x30);

}  // namespace uking::action
