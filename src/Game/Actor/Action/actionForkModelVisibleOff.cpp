#include "Game/Actor/Action/actionForkModelVisibleOff.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkModelVisibleOff::ForkModelVisibleOff(const InitArg& arg) : Fork(arg) {}

ForkModelVisibleOff::~ForkModelVisibleOff() = default;

bool ForkModelVisibleOff::init_(sead::Heap* heap) {
    return Fork::init_(heap);
}

void ForkModelVisibleOff::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);
    if (!*mUseASEvent_s) {
        if (getActor()->getActorFlags2().isOff(ksys::act::Actor::ActorFlag2::Invisible))
            getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
    }
}

void ForkModelVisibleOff::leave_() {
    Fork::leave_();

    ksys::act::Actor* actor = getActor();
    if (actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::Invisible)) {
        actor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
        if (*mUseFadeIn_s) {
            actor->setStartModelOpacity(0.0f);
            actor->setModelOpacity(0.0f);
        }
    }
}

void ForkModelVisibleOff::loadParams_() {
    Fork::loadParams_();
    getStaticParam(&mUseFadeIn_s, "UseFadeIn");
    getStaticParam(&mUseASEvent_s, "UseASEvent");
}

void ForkModelVisibleOff::calc_() {
    Fork::calc_();

    if (!*mUseASEvent_s)
        return;

    if (uking::ai::checkASHoldEventEnd(getActor(), 20, nullptr, 0, 0)) {
        ksys::act::Actor* actor = getActor();
        if (actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::Invisible)) {
            actor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
            if (*mUseFadeIn_s) {
                actor->setStartModelOpacity(0.0f);
                actor->setModelOpacity(0.0f);
            }
        }
    }

    if (uking::ai::checkASHoldEventStart(getActor(), 20, nullptr, 0, 0)) {
        if (getActor()->getActorFlags2().isOff(ksys::act::Actor::ActorFlag2::Invisible))
            getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
    }
}

}  // namespace uking::action
