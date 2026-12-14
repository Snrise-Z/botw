#pragma once

#include "Game/Actor/AI/aiNPCRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Event/evtResidentEvent.h"

namespace uking::ai {

class NPCClerkRoot : public NPCRoot {
    SEAD_RTTI_OVERRIDE(NPCClerkRoot, NPCRoot)
public:
    explicit NPCClerkRoot(const InitArg& arg);
    ~NPCClerkRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void onPreDelete() override;
    bool hasPreDeleteCb() override;
    void loadParams_() override;

protected:
    /// Set while the actor is part of a grouping display, i.e. while it is linked to the items that
    /// are shown together with it.
    /* 0x238 */ bool mIsGroupingDisplayItem{};
    /// Set once the "ClerkAsk" event has been started successfully.
    /* 0x239 */ bool mIsEventCalled{};
    /* 0x240 */ ksys::evt::ResidentEvent mResidentEvent;
};
KSYS_CHECK_SIZE_NX150(NPCClerkRoot, 0x410);

}  // namespace uking::ai
