#include "Game/Actor/Action/actionRegistedActorSetActionBase.h"

namespace uking::action {

RegistedActorSetActionBase::RegistedActorSetActionBase(const InitArg& arg)
    : ksys::act::ai::Action(arg), mRegistedActorSet(*getActor()) {}

RegistedActorSetActionBase::~RegistedActorSetActionBase() = default;

bool RegistedActorSetActionBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void RegistedActorSetActionBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mRegistedActorSet.acquire(*mTeachSelfRegistedActor_s);
}

void RegistedActorSetActionBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void RegistedActorSetActionBase::loadParams_() {
    getStaticParam(&mTeachSelfRegistedActor_s, "TeachSelfRegistedActor");
}

void RegistedActorSetActionBase::calc_() {
    mRegistedActorSet.calc();
}

bool RegistedActorSetActionBase::handleMessage_(const ksys::Message& message) {
    return mRegistedActorSet.handleMessage(message);
}

bool RegistedActorSetActionBase::handleAck_(const ksys::MessageAck& ack) {
    return mRegistedActorSet.handleAck(ack);
}

}  // namespace uking::action
