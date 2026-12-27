#include "Game/Actor/AI/behaviorSignalControl.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

SignalControl::SignalControl(const InitArg& arg) : Behavior(arg) {}

SignalControl::~SignalControl() = default;

bool SignalControl::init_(sead::Heap*) {
    return true;
}

static void emitBasicSignal(ksys::act::Actor* actor, bool on) {
    if (on)
        actor->emitBasicSigOn();
    else
        actor->emitBasicSigOff();
}

void SignalControl::enter() {
    if (*mSignalType_s == 0)
        emitBasicSignal(mActor, *mIsOnOnEnter_s);
}

void SignalControl::calc() {}

void SignalControl::leave() {
    if (*mIsReverseOnLeave_s && *mSignalType_s == 0)
        emitBasicSignal(mActor, !*mIsOnOnEnter_s);
}

void SignalControl::loadParams() {
    getS32(&mSignalType_s, "SignalType");
    getBool(&mIsOnOnEnter_s, "IsOnOnEnter");
    getBool(&mIsReverseOnLeave_s, "IsReverseOnLeave");
}

}  // namespace uking::behavior
