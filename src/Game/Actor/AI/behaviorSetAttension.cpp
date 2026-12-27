#include "Game/Actor/AI/behaviorSetAttension.h"

#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::behavior {

SetAttension::SetAttension(const InitArg& arg) : Behavior(arg) {}

SetAttension::~SetAttension() = default;

bool SetAttension::init_(sead::Heap* heap) {
    return true;
}

void SetAttension::enter() {
    switch (*mSetState) {
    case 0:
    case 2:
        ksys::act::disableAttClient(mActor, mAttKey);
        break;
    case 1:
    case 3:
        ksys::act::enableAttClient(mActor, mAttKey);
        break;
    }
}

void SetAttension::calc() {}

void SetAttension::leave() {
    switch (*mSetState) {
    case 0:
        ksys::act::enableAttClient(mActor, mAttKey);
        break;
    case 1:
        ksys::act::disableAttClient(mActor, mAttKey);
        break;
    }
}

void SetAttension::loadParams() {
    getS32(&mSetState, "SetState");
    getString(&mAttKey, "AttKey");
}

}  // namespace uking::behavior
