#include "Game/Actor/AI/aiEventTagRootAI.h"

#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtCallArg.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtMetadata.h"

namespace uking::ai {

// NON_MATCHING: the compiler schedules the independent member initialisation stores in a
// different order; the initialised values are identical.
EventTagRootAI::EventTagRootAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EventTagRootAI::~EventTagRootAI() {
    // The null statement keeps the destructor user-provided, so the compiler emits the update of
    // the object's vtable pointer like the original does.
    ;
}

bool EventTagRootAI::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EventTagRootAI::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isRootAiParamINot5()) {
        mPrevEventState = mEventState;
        mEventState = 0;
        mEventStateTimer = 0;
        mLastBasicSig = mActor->checkBasicSig();
    }

    auto* actor = mActor;
    if (actor->getFieldBodyGroup()) {
        actor->requestUpdate();
        sead::Matrix34f mtx;
        actor->getHomeMtx(&mtx);
        actor->setMtx(mtx, true, true);
        actor->nullsub_4648();
    }
}

// NON_MATCHING: the compiler materialises the two candidate map unit parameter pointers in the
// opposite order, so the conditional select operands are swapped; the selected value is the same.
void EventTagRootAI::calc_() {
    {
        auto* actor = mActor;
        if (actor->getFieldBodyGroup()) {
            actor->requestUpdate();
            sead::Matrix34f mtx;
            actor->getHomeMtx(&mtx);
            actor->setMtx(mtx, true, true);
            actor->nullsub_4648();
        }
    }

    auto* actor = mActor;
    const bool launch_by_signal =
        *(actor->checkBasicSig() ? mLaunchEventByOnSignal_m : mLaunchEventByOffSignal_m);
    const bool basic_sig_changed = actor->checkBasicSig() != mLastBasicSig;

    if (!launch_by_signal) {
        if (basic_sig_changed) {
            mPrevEventState = mEventState;
            mEventState = 0;
            mEventStateTimer = 0;
            auto* emit_actor = mActor;
            if (emit_actor->checkBasicSig())
                emit_actor->emitBasicSigOn();
            else
                emit_actor->emitBasicSigOff();
        }
    } else if (basic_sig_changed) {
        mPrevEventState = mEventState;
        mEventState = 1;
        mEventStateTimer = 0;
    }

    updateEventState();

    if (static_cast<u32>(mEventState - 1) < 2)
        actor->requestUpdate();

    mLastBasicSig = mActor->checkBasicSig();
}

// NON_MATCHING: the compiler reloads the actor pointer and the event state from memory instead of
// keeping them live, and spills the event launch result; the control flow and values are identical.
void EventTagRootAI::updateEventState() {
    if (mEventState == 2) {
        auto* actor = mActor;
        if (actor->checkFlag(ksys::act::Actor::ActorFlag::IsEventStarted)) {
            mPrevEventState = mEventState;
            mEventState = 3;
            mEventStateTimer = 0;
            return;
        }
        actor->checkFlag(ksys::act::Actor::ActorFlag::IsEventStartFailed);
    } else if (mEventState == 0) {
        ++mEventStateTimer;
        return;
    }

    if (static_cast<u32>(mEventState - 1) < 2) {
        const s32 result = callEvent();
        if (result != 4 && result != mEventState) {
            mPrevEventState = mEventState;
            mEventState = result;
            mEventStateTimer = 0;
            return;
        }
    }

    ++mEventStateTimer;
}

// NON_MATCHING: the compiler stores the CallArg boolean flags and the launch result separately and
// orders the Metadata destructor and the result selection differently; the same calls are made with
// the same arguments.
s32 EventTagRootAI::callEvent() {
    if (!returnFalseIfDemo021_0_008_2_008_4())
        return 3;

    auto* actor = mActor;
    actor->setFlag(ksys::act::Actor::ActorFlag::IsEventStarted, false);
    actor->setFlag(ksys::act::Actor::ActorFlag::IsEventStartFailed, false);

    ksys::evt::Metadata metadata;
    metadata.init(mEventFlowName_m.cstr(), mEventFlowEntryName_m.cstr(), "");

    ksys::evt::CallArg arg;
    arg.mTransform = actor->getMtx();
    arg.mIsForceStart = true;
    arg.mIsAsync = true;
    arg.mMetadata = &metadata;
    arg.mUserData = nullptr;
    arg.mActor = actor;

    return ksys::evt::Manager::instance()->callEvent(&arg) ? 2 : 4;
}

bool EventTagRootAI::returnFalseIfDemo021_0_008_2_008_4() {
    if (mEventFlowName_m.isEmpty())
        return false;
    if (mEventFlowName_m == "Demo021_0")
        return false;
    if (mEventFlowName_m == "Demo008_2")
        return false;
    if (mEventFlowName_m == "Demo008_4")
        return false;
    return true;
}

void EventTagRootAI::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EventTagRootAI::loadParams_() {
    getMapUnitParam(&mLaunchEventByOnSignal_m, "LaunchEventByOnSignal");
    getMapUnitParam(&mLaunchEventByOffSignal_m, "LaunchEventByOffSignal");
    getMapUnitParam(&mIsEndlessEvent_m, "IsEndlessEvent");
    getMapUnitParam(&mEventFlowName_m, "EventFlowName");
    getMapUnitParam(&mEventFlowEntryName_m, "EventFlowEntryName");
}

}  // namespace uking::ai
