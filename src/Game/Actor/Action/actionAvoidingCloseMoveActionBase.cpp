#include "Game/Actor/Action/actionAvoidingCloseMoveActionBase.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

AvoidingCloseMoveActionBase::AvoidingCloseMoveActionBase(const InitArg& arg)
    : AvoidingCloseMoveBase(arg) {}

AvoidingCloseMoveActionBase::~AvoidingCloseMoveActionBase() {
    // The explicit member destructor call keeps the vtable store in the generated destructor;
    // VFRValue's destructor is trivial, so this is equivalent to the implicit call.
    mMoveSpeed.~VFRValue();
}

bool AvoidingCloseMoveActionBase::init_(sead::Heap* heap) {
    return AvoidingCloseMoveBase::init_(heap);
}

void AvoidingCloseMoveActionBase::enter_(ksys::act::ai::InlineParamPack* params) {
    AvoidingCloseMoveBase::enter_(params);

    // The actor starts moving at its current horizontal speed.
    auto* actor = mActor;
    const sead::Vector3f& velocity = actor->getVelocity();
    const f32 speed = sead::Mathf::sqrt(velocity.x * velocity.x + velocity.z * velocity.z);
    mMoveSpeed.value = speed;
    mMoveSpeed.prev_value = speed;

    auto* cc = actor->getCharacterController();
    if (!cc)
        return;

    cc->resetMovementState();
    cc->setSpeed(mMoveSpeed.value * 30.0f);
}

void AvoidingCloseMoveActionBase::leave_() {
    AvoidingCloseMoveBase::leave_();
}

void AvoidingCloseMoveActionBase::loadParams_() {
    AvoidingCloseMoveBase::loadParams_();
}

// Accelerates or decelerates the actor towards the speed it needs to approach its target. When the
// nav mesh is visible ahead of the actor, the speed is halved and then limited by the distance the
// nav mesh extends; otherwise it is chased by at most a tenth of the difference per frame.
// NON_MATCHING: the front direction and the hit position are laid out one slot higher on the stack
// and the hit position is read as floats rather than as words for the NaN tests; every check, call,
// value and return value is identical.
bool AvoidingCloseMoveActionBase::moveCharacterController(f32 target_dist,
                                                          ksys::phys::CharacterController* cc,
                                                          const sead::Vector3f& dir) {
    sead::Vector3f hit_pos;
    const sead::Vector3f front_dir = mActor->getMtx().getBase(2);
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    if (uking::act::checkNavMeshLineOfSightAlongDir(2.0f, mActor, front_dir, &hit_pos, 1,
                                                    nullptr) &&
        !sead::Mathf::isNan(hit_pos.x) && !sead::Mathf::isNan(hit_pos.y) &&
        !sead::Mathf::isNan(hit_pos.z)) {
        const sead::Vector3f delta = hit_pos - pos;
        const f32 dist = sead::Mathf::sqrt(delta.x * delta.x + delta.z * delta.z);
        if (dist < getSpeed() * 0.1f)
            return false;

        mMoveSpeed.chase(dist * 0.5f, 1.0f);
        mMoveSpeed.setToMin(getSpeed());
    } else {
        mMoveSpeed.chase(getSpeed(), sead::Mathf::abs(mMoveSpeed.value - getSpeed()) * 0.1f);
        mMoveSpeed.setToMin(target_dist);
    }

    mMoveSpeed.updateStats();
    uking::act::setCharacterControllerMoveSpeedPerFrame(cc, mMoveSpeed.value);
    uking::act::setCharacterControllerFrontDir(cc, front_dir);
    return true;
}

void AvoidingCloseMoveActionBase::calc_() {
    AvoidingCloseMoveBase::calc_();
}

}  // namespace uking::action
