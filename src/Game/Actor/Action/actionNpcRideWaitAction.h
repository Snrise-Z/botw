#pragma once

#include "Game/Actor/NPC/Action/actionNPCWaitAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NpcRideWaitAction : public NPCWaitAction {
    SEAD_RTTI_OVERRIDE(NpcRideWaitAction, NPCWaitAction)
public:
    explicit NpcRideWaitAction(const InitArg& arg);
    ~NpcRideWaitAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x38
    float* mGearSpeed_d{};
    /// Gear speed that is forwarded to the actor's AS list.
    /* 0x40 */ f32 mGearSpeed{};
};
KSYS_CHECK_SIZE_NX150(NpcRideWaitAction, 0x48);

}  // namespace uking::action
