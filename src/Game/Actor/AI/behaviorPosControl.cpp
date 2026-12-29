#include "Game/Actor/AI/behaviorPosControl.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"

namespace uking::behavior {

PosControl::PosControl(const InitArg& arg) : Behavior(arg) {}

bool PosControl::init_(sead::Heap*) {
    return true;
}

void PosControl::enter() {}

void PosControl::calc() {
    auto* body = mActor->getMainBody();
    if (!body)
        return;

    sead::Matrix34f home_mtx;
    mActor->getHomeMtx(&home_mtx);
    sead::Vector3f impulse{0.0f, *mImpulse, 0.0f};
    impulse.rotate(home_mtx);
    impulse *= ksys::VFR::instance()->getDeltaFrame();
    body->applyLinearImpulse(impulse * body->getTimeFactor());
}

void PosControl::leave() {}

void PosControl::loadParams() {
    getF32(&mImpulse, "Impulse");
}

}  // namespace uking::behavior
