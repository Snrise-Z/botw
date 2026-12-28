#include "Game/Actor/Action/actionGearStop.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

GearStop::GearStop(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GearStop::~GearStop() = default;

bool GearStop::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void GearStop::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    if (auto* body = actor->getMainBody()) {
        const f32 speed = body->getAngularVelocity().length();
        mAngularSpeed.value = speed;
        mAngularSpeed.prev_value = speed;
    }
    actor->emitBasicSigOff();
}

void GearStop::leave_() {
    ksys::act::ai::Action::leave_();
}

void GearStop::loadParams_() {
    getMapUnitParam(&mDgnRotDir_m, "DgnRotDir");
    getMapUnitParam(&mRotateDamp_m, "RotateDamp");
}

void GearStop::calc_() {
    auto* actor = mActor;
    mAngularSpeed *= *mRotateDamp_m;
    mAngularSpeed.updateStats();

    if (auto* body = actor->getMainBody()) {
        sead::Vector3f axis = actor->getMtx().getBase(2);
        axis.normalize();
        if (*mDgnRotDir_m == 0)
            axis.negate();
        axis *= mAngularSpeed.value;
        body->setAngularVelocity(axis);
    }
}

}  // namespace uking::action
