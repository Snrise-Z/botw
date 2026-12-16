#include "Game/Actor/Action/actionEventSetFixed.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

EventSetFixed::EventSetFixed(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventSetFixed::~EventSetFixed() = default;

bool EventSetFixed::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool EventSetFixed::oneShot_() {
    auto* actor = mActor;
    auto* cc = actor->getCharacterController();
    auto* body = actor->getMainBody();

    if (cc) {
        cc->mFlags2.setBit(10);
        cc->mFlags2.setBit(11);
        cc->setVelocity(sead::Vector3f::zero);
        cc->setAngularVelocity(sead::Vector3f::zero);
        *mIsChangeToFixedInDemo_a = true;
    } else if (body) {
        if (body->getMotionType() == ksys::phys::MotionType::Dynamic &&
            !body->hasFlag(ksys::phys::RigidBody::Flag::Fixed)) {
            body->setFixed(ksys::phys::Fixed{true}, ksys::phys::PreserveVelocities{false});
            *mIsChangeToFixedInDemo_a = true;
        }
    }

    return true;
}

void EventSetFixed::loadParams_() {
    getAITreeVariable(&mIsChangeToFixedInDemo_a, "IsChangeToFixedInDemo");
}

}  // namespace uking::action
