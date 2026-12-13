#include "Game/Actor/Area/Action/actionAreaHorseSpeedLimitAction.h"

#include "Game/Actor/Horse/actHorseBase.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

AreaHorseSpeedLimitAction::AreaHorseSpeedLimitAction(const InitArg& arg) : AreaActionBase(arg) {}

AreaHorseSpeedLimitAction::~AreaHorseSpeedLimitAction() {
    mContactLayers.freeBuffer();
}

// NON_MATCHING: the original keeps the default construction of the first contact layer interleaved
// with the buffer pointer update, while ours folds it into the layer assignment; only the
// instruction schedule and the pre-indexed store differ.
bool AreaHorseSpeedLimitAction::init_(sead::Heap* heap) {
    if (!mContactLayers.tryAllocBuffer(2, heap))
        return false;

    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorEnemy;
    mContactLayers[1].layer = ksys::phys::ContactLayer::SensorHorse;
    return true;
}

// NON_MATCHING: the message type temporary is spilled to a different but equivalent stack slot;
// the rest is identical.
bool AreaHorseSpeedLimitAction::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    ksys::act::ActorLinkConstDataAccess horse_accessor;
    horse_accessor.acquireActor(*accessor);
    if (uking::act::HorseBase::isHorse(horse_accessor)) {
        sendMessageMaybe(*horse_accessor.getMessageTransceiverId(), ksys::MessageType(0x03800014),
                         nullptr);
    }
    return false;
}

const sead::Buffer<uking::act::ObserverContactLayer>*
AreaHorseSpeedLimitAction::getContactLayers() const {
    return &mContactLayers;
}

}  // namespace uking::action
