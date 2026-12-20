#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Actor that the event system places in the map to run an event flow: the "EventTag" actors
/// launch the event flow that their EventTagRootAI is configured with, and the "SignalFlowchart"
/// actors run the event flow of that name.
class EventTag : public Actor {
    SEAD_RTTI_OVERRIDE(EventTag, Actor)
public:
    explicit EventTag(const CreateArg& arg);
    ~EventTag() override;

    static EventTag* construct(const CreateArg& arg, sead::Heap* heap);

private:
    /// Advances this actor's root AI.
    void calcAi();

    /// Registered as the Calc3 job of SignalFlowchart actors and as the Calc3Alt job of EventTag
    /// actors.
    /* 0x840 */ BaseProcJobHandlerT<EventTag> mCalc3JobHandler{this, &EventTag::calcAi};
    /// Registered as the Calc1 job of EventTag actors.
    /* 0x890 */ BaseProcJobHandlerT<EventTag> mCalc1JobHandler{this, &EventTag::calcAi};
    /// Latched when the push of one of this actor's jobs is skipped; cleared once calcAi has run.
    /* 0x8e0 */ bool mSkipCalc = false;
    /// Set for the "SignalFlowchart" actors, which use the Calc3 job instead of Calc1/Calc3Alt.
    /* 0x8e1 */ bool mIsSignalFlowchart = false;
    /// Number of job queues that the last job push request pushed; -1 when there was none.
    /* 0x8e2 */ s8 mPushedJobQueueCount = -1;
};
KSYS_CHECK_SIZE_NX150(EventTag, 0x8e8);

}  // namespace ksys::act
