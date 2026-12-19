#include "Game/Actor/Action/actionControlBombEffect.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

namespace {
/// Sent to the observed actor to notify it that the bomb's blast area is active.
constexpr u32 cBombEffectMessage = 0x0800000b;
}  // namespace

ControlBombEffect::ControlBombEffect(const InitArg& arg) : AreaActionBase(arg) {}

ControlBombEffect::~ControlBombEffect() {
    mContactLayers.freeBuffer();
}

// NON_MATCHING: the original also stores the contact layer's default value (SensorEnd) before
// it is overwritten with SensorObject; this compiler eliminates that dead store.
bool ControlBombEffect::init_(sead::Heap* heap) {
    if (!mContactLayers.tryAllocBuffer(1, heap))
        return false;

    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorObject;
    return true;
}

void ControlBombEffect::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
}

void ControlBombEffect::leave_() {
    AreaActionBase::leave_();
}

void ControlBombEffect::loadParams_() {}

void ControlBombEffect::calc_() {
    AreaActionBase::calc_();
}

// NON_MATCHING: the message type temporary is spilled to a different but equivalent stack slot,
// so the address computation and store use a different addressing form.
bool ControlBombEffect::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!accessor->hasProc())
        return false;

    mActor->sendMessageMaybe(*accessor->getMessageTransceiverId(),
                             ksys::MessageType(cBombEffectMessage), nullptr, true);
    return false;
}

const sead::Buffer<uking::act::ObserverContactLayer>* ControlBombEffect::getContactLayers() const {
    return &mContactLayers;
}

}  // namespace uking::action
