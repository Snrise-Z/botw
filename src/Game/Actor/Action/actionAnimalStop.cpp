#include "Game/Actor/Action/actionAnimalStop.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

AnimalStop::AnimalStop(const InitArg& arg) : HorseWaitAction(arg) {}

AnimalStop::~AnimalStop() = default;

bool AnimalStop::init_(sead::Heap* heap) {
    return HorseWaitAction::init_(heap);
}

void AnimalStop::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseWaitAction::enter_(params);
    auto* list = mActor->getASList();
    auto* rideable = mActor->getRideableUnchecked();
    if (!list || !rideable) {
        setFailed();
        return;
    }

    auto& flags = rideable->mASController.mASRequestFlags;
    if (!(flags & 2))
        flags |= 2;
}

void AnimalStop::leave_() {
    HorseWaitAction::leave_();
    if (auto* rideable = mActor->getRideableUnchecked())
        rideable->updateFlagFromGParamMaybe();
}

void AnimalStop::loadParams_() {
    HorseWaitAction::loadParams_();
    getStaticParam(&mIsFixAxisY_s, "IsFixAxisY");
}

// NON_MATCHING: The angular velocity sample occupies a separate stack slot and the compiler
// loads its last component later in the squared-length calculation.
void AnimalStop::calc_() {
    HorseWaitAction::calc_();
    if (!*mIsFixAxisY_s)
        return;

    auto* list = mActor->getASList();
    if (!list || !(list->getAnimDrivenRotVec().squaredLength() < sead::Mathf::epsilon()))
        return;
    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;

    sead::Vector3f angular_velocity;
    controller->getAngularVelocity(&angular_velocity);
    if (angular_velocity.squaredLength() < sead::Mathf::epsilon()) {
        sead::Matrix34f transform;
        controller->getRigidBodyTransform(&transform);
        if (!transform.getBase(1).equals(-controller->mGravityDir, 0.001f)) {
            sead::Vector3f correction;
            controller->computeAngularVelocityForUpDirection(&correction, -controller->mGravityDir,
                                                             true);
            controller->setAngularVelocity(correction * 0.05f);
        }
    }
}

}  // namespace uking::action
