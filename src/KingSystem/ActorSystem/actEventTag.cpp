#include "KingSystem/ActorSystem/actEventTag.h"

#include <basis/seadNew.h>
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace ksys::act {

EventTag* EventTag::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) EventTag(arg);
}

EventTag::EventTag(const CreateArg& arg) : Actor(arg) {
    // EventTag actors do not use any of the job handlers that Actor registers.
    mJobHandlers.fill(nullptr);

    if (getName() == "SignalFlowchart") {
        mJobHandlers[u32(JobType::Calc3)] = &mCalc3JobHandler;
        mIsSignalFlowchart = true;
    } else if (getName() == "EventTag") {
        mJobHandlers[u32(JobType::Calc1)] = &mCalc1JobHandler;
        mJobHandlers[u32(JobType::Calc3Alt)] = &mCalc3JobHandler;
    }
}

EventTag::~EventTag() {}

void EventTag::calcAi() {
    if (deleteIfPlacementStuff())
        return;

    if (auto* root_ai = getRootAi())
        root_ai->calc();

    mSkipCalc = false;
}

}  // namespace ksys::act
