#include "Game/Actor/Area/Action/actionAreaActorObserve.h"

namespace uking::action {

AreaActorObserve::AreaActorObserve(const InitArg& arg) : AreaActionBase(arg) {}

AreaActorObserve::~AreaActorObserve() {
    mContactLayers.freeBuffer();
}

bool AreaActorObserve::init_(sead::Heap* heap) {
    return AreaActionBase::init_(heap);
}

void AreaActorObserve::loadParams_() {
    getMapUnitParam(&mCount_m, "Count");
    getMapUnitParam(&mIsSendMessage_m, "IsSendMessage");
    getMapUnitParam(&mDefaultBasicSignal_m, "DefaultBasicSignal");
    loadMapUnitParams();
}

void AreaActorObserve::loadMapUnitParams() {}

bool AreaActorObserve::isObserveTarget(ksys::act::ActorLinkConstDataAccess*) {
    return false;
}

}  // namespace uking::action
