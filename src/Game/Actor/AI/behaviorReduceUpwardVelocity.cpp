#include "Game/Actor/AI/behaviorReduceUpwardVelocity.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::behavior {

ReduceUpwardVelocity::ReduceUpwardVelocity(const InitArg& arg) : Behavior(arg) {}

ReduceUpwardVelocity::~ReduceUpwardVelocity() = default;

bool ReduceUpwardVelocity::init_(sead::Heap* heap) {
    return true;
}

void ReduceUpwardVelocity::enter() {}

void ReduceUpwardVelocity::calc() {
    auto* cc = mActor->getCharacterController();
    if (!cc || cc->getState() != 1)
        return;

    const f32 upward_speed = sead::Mathf::max(0.0f, cc->getVelocity().y);
    const f32 impulse = sead::Mathf::max(*mMinDownImpulse, upward_speed) * *mImpulseScale;
    cc->addImpulse(cc->mGravityDir * cc->getMass() * impulse);
}

void ReduceUpwardVelocity::leave() {}

void ReduceUpwardVelocity::loadParams() {
    getF32(&mImpulseScale, "ImpulseScale");
    getF32(&mMinDownImpulse, "MinDownImpulse");
}

}  // namespace uking::behavior
