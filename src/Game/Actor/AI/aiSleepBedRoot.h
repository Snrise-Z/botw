#pragma once

#include "Game/Actor/System/actAttentionBinder.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"

namespace ksys {
class Message;
}

namespace uking::ai {

class SleepBedRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SleepBedRoot, ksys::act::ai::Ai)
public:
    /// Binder for the "Sleep" attention client of the bed.
    class AttentionBinder : public uking::act::AttentionBinder {
    public:
        AttentionBinder() : uking::act::AttentionBinder(ksys::act::AttActionCode::Sleep) {}
        ~AttentionBinder() override;
    };

    explicit SleepBedRoot(const InitArg& arg);
    ~SleepBedRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /* 0x38 */ AttentionBinder mAttentionBinder;
    /// Link of the "Demo007_0" event that is started while the player sleeps in the bed.
    /* 0x78 */ ksys::evt::BaseProcLinkForEvent mEvent;
};
KSYS_CHECK_SIZE_NX150(SleepBedRoot, 0x238);

}  // namespace uking::ai
