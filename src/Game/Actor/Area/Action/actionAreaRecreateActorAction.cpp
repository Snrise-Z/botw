#include "Game/Actor/Area/Action/actionAreaRecreateActorAction.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::action {

AreaRecreateActorAction::AreaRecreateActorAction(const InitArg& arg) : AreaActionBase(arg) {}

AreaRecreateActorAction::~AreaRecreateActorAction() {
    mContactLayers.freeBuffer();
}

// NON_MATCHING: the original keeps the default construction of the first contact layer interleaved
// with the buffer pointer update, while ours folds it into the layer assignment; only the
// instruction schedule and the pre-indexed store differ.
bool AreaRecreateActorAction::init_(sead::Heap* heap) {
    if (!mContactLayers.tryAllocBuffer(2, heap))
        return false;

    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorObject;
    mContactLayers[1].layer = ksys::phys::ContactLayer::SensorSmallObject;
    return true;
}

bool AreaRecreateActorAction::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!mActor)
        return true;

    mActor->requestRecreateLinkedActor(accessor);
    return false;
}

const sead::Buffer<uking::act::ObserverContactLayer>*
AreaRecreateActorAction::getContactLayers() const {
    return &mContactLayers;
}

}  // namespace uking::action
