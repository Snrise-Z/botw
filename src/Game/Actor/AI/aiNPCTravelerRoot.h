#pragma once

#include <thread/seadCriticalSection.h>
#include "Game/Actor/AI/aiNPCRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {
class NPC;
}

namespace uking::ai {

class NPCTravelerRoot : public NPCRoot {
    SEAD_RTTI_OVERRIDE(NPCTravelerRoot, NPCRoot)
public:
    explicit NPCTravelerRoot(const InitArg& arg);
    ~NPCTravelerRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void onPreDelete() override;
    bool hasPreDeleteCb() override;
    void loadParams_() override;
    void changeToDefaultState() override;

protected:
    /// User data attached to the "chase" message that tells the NPC's mount to chase the NPC.
    struct ChaseMessage {
        /* 0x00 */ sead::CriticalSection lock;
        /* 0x40 */ ksys::act::BaseProcLink target;
        /* 0x50 */ f32 distance = 0.0f;
    };
    KSYS_CHECK_SIZE_NX150(ChaseMessage, 0x58);

    // static_param at offset 0x238
    const bool* mIsRiderChangableAction_s{};
    /// Set once the AI has switched the NPC to the "Rest" child because it is a warp horse.
    /* 0x240 */ bool mIsResting{};
    /// The actor as an NPC, or null if the actor is not an NPC.
    /* 0x248 */ uking::act::NPC* mNpc{};
    /* 0x250 */ ChaseMessage mChaseMessage;
    /// Timer that the "Timeline" state counts down while the NPC is riding; a message resets it.
    /* 0x2a8 */ ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(NPCTravelerRoot, 0x2b8);

}  // namespace uking::ai
