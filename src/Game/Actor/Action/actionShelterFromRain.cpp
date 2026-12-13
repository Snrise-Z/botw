#include "Game/Actor/Action/actionShelterFromRain.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Thread/MessageAck.h"

namespace uking::action {

// Message 0x75: asks the actor in the area to be sheltered from the rain.
static constexpr u32 cShelterRequestMessage = 0x8000075;
// Message 0x76: tells the actor in the area that the shelter is no longer needed.
static constexpr u32 cShelterCancelMessage = 0x8000076;

ShelterFromRain::ShelterFromRain(const InitArg& arg) : AreaActionBase(arg) {}

// NON_MATCHING: the destructor itself matches, but the non-virtual thunk variants are scheduled
// differently (the compiler keeps the unadjusted pointer in a second register instead of rebasing
// it once); equivalent logic.
ShelterFromRain::~ShelterFromRain() {
    mContactLayers.freeBuffer();
}

bool ShelterFromRain::init_(sead::Heap* heap) {
    mContactLayers.tryAllocBuffer(1, heap);
    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorNPC;
    return true;
}

void ShelterFromRain::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
}

void ShelterFromRain::leave_() {
    AreaActionBase::leave_();
}

void ShelterFromRain::loadParams_() {
    getMapUnitParam(&mShelterFromRainTagType_m, "ShelterFromRainTagType");
}

// NON_MATCHING: the original guards the message reference against null before use; the optimizer
// drops the guard because reference parameters are assumed to be dereferenceable. The rest is
// identical.
bool ShelterFromRain::handleMessage_(const ksys::Message& message) {
    if (message.getType().value != cShelterCancelMessage)
        return false;

    mIsSheltered = false;
    return true;
}

// NON_MATCHING: the original guards the message reference against null before use; the optimizer
// drops the guard because reference parameters are assumed to be dereferenceable. The rest is
// identical.
bool ShelterFromRain::handleAck_(const ksys::MessageAck& message) {
    if (message.getType().value != cShelterRequestMessage)
        return false;

    if (!message.isDestinationValid())
        return false;

    if (!message.isSuccess())
        return false;

    mIsSheltered = true;
    return true;
}

// NON_MATCHING: the message type temporary is spilled to a different but equivalent stack slot,
// so the address computation and store use a different addressing form.
bool ShelterFromRain::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    ksys::act::BaseProcLink link;
    ksys::act::ActorLinkConstDataAccess observer_accessor;

    if (!accessor->linkAcquire(&link))
        return false;

    if (!ksys::act::acquireActor(&link, &observer_accessor))
        return false;

    if (mIsSheltered)
        return false;

    if (mSentShelterRequest)
        return false;

    if (!observer_accessor.isNPCProfile())
        return false;

    if (uking::act::isNpcWithFlagBit40000(observer_accessor))
        return false;

    const bool riding = ksys::act::isRidingActor(&observer_accessor);
    switch (*mShelterFromRainTagType_m) {
    case 0:
        break;
    case 1:
        if (riding)
            return false;
        break;
    case 2:
        if (!riding)
            return false;
        break;
    default:
        return false;
    }

    mSentShelterRequest = true;
    mShelterMtx = getActor()->getMtx();
    sendMessageMaybe(*observer_accessor.getMessageTransceiverId(),
                     ksys::MessageType(cShelterRequestMessage), &mShelterMtx);
    return false;
}

const sead::Buffer<uking::act::ObserverContactLayer>* ShelterFromRain::getContactLayers() const {
    return &mContactLayers;
}

void ShelterFromRain::calc_() {
    AreaActionBase::calc_();
    mSentShelterRequest = false;
}

}  // namespace uking::action
