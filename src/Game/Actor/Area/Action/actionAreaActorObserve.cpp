#include "Game/Actor/Area/Action/actionAreaActorObserve.h"

#include "Game/Actor/Area/actAreaManagement.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

// Message 0x03000009: tells the observed actor that it was heard.
static constexpr u32 cHeardMessage = 0x03000009;

AreaActorObserve::AreaActorObserve(const InitArg& arg) : AreaActionBase(arg) {}

AreaActorObserve::~AreaActorObserve() {
    mContactLayers.freeBuffer();
}

bool AreaActorObserve::init_(sead::Heap* heap) {
    mContactLayers.tryAllocBuffer(7, heap);
    if (!mContactLayers.isBufferReady())
        return false;

    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorObject;
    mContactLayers[1].layer = ksys::phys::ContactLayer::SensorSmallObject;
    mContactLayers[2].layer = ksys::phys::ContactLayer::SensorEnemy;
    mContactLayers[4].layer = ksys::phys::ContactLayer::SensorHorse;
    mContactLayers[3].layer = ksys::phys::ContactLayer::SensorNPC;
    mContactLayers[5].layer = ksys::phys::ContactLayer::SensorChemical;
    mContactLayers[6].layer = ksys::phys::ContactLayer::SensorAttackPlayer;
    return true;
}

void AreaActorObserve::loadParams_() {
    getMapUnitParam(&mCount_m, "Count");
    getMapUnitParam(&mIsSendMessage_m, "IsSendMessage");
    getMapUnitParam(&mDefaultBasicSignal_m, "DefaultBasicSignal");
    loadMapUnitParams();
}

void AreaActorObserve::loadMapUnitParams() {}

void AreaActorObserve::preObserve() {
    mObservedCount = 0;
}

// NON_MATCHING: the message type temporary is spilled to a slightly different stack slot, so the
// address computation and store use a different offset; the logic and calls are identical.
bool AreaActorObserve::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!accessor->hasProc())
        return false;

    if (isObserveTarget(accessor)) {
        ++mObservedCount;
        if (*mIsSendMessage_m) {
            sendMessageMaybe(*accessor->getMessageTransceiverId(), ksys::MessageType(cHeardMessage),
                             nullptr);
        }
    }

    if (*mIsSendMessage_m)
        return false;

    return *mCount_m <= mObservedCount;
}

void AreaActorObserve::postObserve() {
    auto* area_management = sead::DynamicCast<uking::act::AreaManagement>(mActor);
    if (area_management && area_management->mIsSpawned) {
        if (*mCount_m <= mObservedCount)
            mActor->emitBasicSigOn();
        else
            mActor->emitBasicSigOff();
    } else {
        if (*mDefaultBasicSignal_m)
            mActor->emitBasicSigOn();
        else
            mActor->emitBasicSigOff();
    }
}

bool AreaActorObserve::isObserveTarget(ksys::act::ActorLinkConstDataAccess*) {
    return false;
}

const sead::Buffer<uking::act::ObserverContactLayer>* AreaActorObserve::getContactLayers() const {
    return &mContactLayers;
}

}  // namespace uking::action
