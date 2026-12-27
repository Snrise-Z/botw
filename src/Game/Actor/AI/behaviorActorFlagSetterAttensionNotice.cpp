#include "Game/Actor/AI/behaviorActorFlagSetterAttensionNotice.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

ActorFlagSetterAttensionNotice::ActorFlagSetterAttensionNotice(const InitArg& arg)
    : Behavior(arg) {}

ActorFlagSetterAttensionNotice::~ActorFlagSetterAttensionNotice() = default;

bool ActorFlagSetterAttensionNotice::init_(sead::Heap* heap) {
    return true;
}

void ActorFlagSetterAttensionNotice::enter() {
    using Flag = ksys::act::Actor::ActorFlag2;
    switch (*mMode) {
    case 0:
        mActor->getActorFlags2().change(Flag::IsAlert, *mSetValue);
        break;
    case 1:
        mActor->getActorFlags2().change(Flag::IsAware, *mSetValue);
        break;
    case 2:
        mActor->getActorFlags2().change(Flag::IsAlert, *mSetValue);
        mActor->getActorFlags2().change(Flag::IsAware, *mSetValue);
        break;
    }
}

void ActorFlagSetterAttensionNotice::calc() {}

void ActorFlagSetterAttensionNotice::leave() {}

void ActorFlagSetterAttensionNotice::loadParams() {
    getS32(&mMode, "Mode");
    getBool(&mSetValue, "SetValue");
}

}  // namespace uking::behavior
