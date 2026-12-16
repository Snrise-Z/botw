#include "Game/Actor/Action/actionChangeFreeMovingForDemo.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

ChangeFreeMovingForDemo::ChangeFreeMovingForDemo(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ChangeFreeMovingForDemo::~ChangeFreeMovingForDemo() = default;

bool ChangeFreeMovingForDemo::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ChangeFreeMovingForDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* body = mActor->getMainBody()) {
        if (*mSetFreeMoving_d)
            body->setGravityFactor(0.0f);
        else
            body->setGravityFactor(1.0f);
    } else if (auto* cc = mActor->getCharacterController()) {
        if (*mSetFreeMoving_d) {
            cc->setMotionType(static_cast<u64>(ksys::act::MotionType::Hover));
            cc->setGravityFactor(0.0f);
        } else {
            cc->setMotionType(static_cast<u64>(ksys::act::MotionType::Normal));
            cc->setGravityFactor(1.0f);
        }
    }
    setFinished();
}

void ChangeFreeMovingForDemo::leave_() {
    ksys::act::ai::Action::leave_();
}

void ChangeFreeMovingForDemo::loadParams_() {
    getDynamicParam(&mSetFreeMoving_d, "SetFreeMoving");
}

void ChangeFreeMovingForDemo::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
