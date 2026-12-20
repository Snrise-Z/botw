#include "Game/Actor/Action/actionAnimalTurn.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

AnimalTurn::AnimalTurn(const InitArg& arg) : PlayASForAnimalUnit(arg) {}

AnimalTurn::~AnimalTurn() = default;

bool AnimalTurn::init_(sead::Heap* heap) {
    return PlayASForAnimalUnit::init_(heap);
}

// NON_MATCHING: codegen only. The compiler sinks the side-selection arithmetic into the branch
// that uses it, lowers the dot-product clamp to a different branch layout, and addresses the
// controller velocity through a local base pointer instead of fixed offsets. The values computed,
// the calls made and the conditions tested are identical.
void AnimalTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* as_list = mActor->getASList();
    auto* cc = mActor->getCharacterController();
    auto* rideable = mActor->getRideableUnchecked();
    if (!as_list || !cc || !rideable)
        return setFailed();

    sead::Matrix34f mtx;
    cc->getRigidBodyTransform(&mtx);
    cc->setRequestedVelocity(mtx.getBase(2));

    const sead::Vector3f* target_pos = mTargetPos_d;
    sead::Vector3f pos;
    cc->getCurrentRigidBodyPosition(&pos);

    sead::Vector3f dir = *target_pos - pos;
    dir.y = 0.0f;
    dir.normalize();
    if (dir.isNan() || dir == sead::Vector3f(0.0f, 0.0f, 0.0f))
        dir = cc->mVelocity;

    f32 angle = sead::Mathf::acos(sead::Mathf::clamp(dir.dot(cc->mVelocity), -1.0f, 1.0f));
    const f32 side = dir.z * cc->mVelocity.x - dir.x * cc->mVelocity.z >= 0.0f ? 1.0f : -1.0f;
    angle = sead::Mathf::clamp(angle, 0.0f, *mRotateAngleMax_s);

    if (angle <= *mFinishAngleRange_s) {
        updateAnimalGear();
        setFinished();
    } else {
        as_list->setObjectValue(1, 0, 0.0f);
        as_list->setObjectValue(2, 0, 0.0f);
        as_list->setObjectValue(9, 0, -sead::Mathf::rad2deg(angle * side));
        PlayASForAnimalUnit::enter_(params);
    }
}

void AnimalTurn::leave_() {
    PlayASForAnimalUnit::leave_();
}

void AnimalTurn::loadParams_() {
    PlayASForAnimalUnit::loadParams_();
    getStaticParam(&mAnimPlayRate_s, "AnimPlayRate");
    getStaticParam(&mFinishAngleRange_s, "FinishAngleRange");
    getStaticParam(&mRotateAngleMax_s, "RotateAngleMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: codegen only. The compiler sinks the side-selection arithmetic into the branch
// that uses it, lowers the dot-product clamp to a different branch layout, and addresses the
// controller velocity through a local base pointer instead of fixed offsets. The values computed,
// the calls made and the conditions tested are identical.
void AnimalTurn::calc_() {
    auto* as_list = mActor->getASList();
    auto* cc = mActor->getCharacterController();
    auto* rideable = mActor->getRideableUnchecked();
    if (!as_list || !cc || !rideable)
        return setFailed();

    updateChangeableTimer();

    if (mASKeyName_s == as_list->getCurrentASName(0, 0)) {
        if (isFinishedAS(0, 0)) {
            updateAnimalGear();
            setFinished();
        }
    }

    if (isFinished() || isFailed()) {
        updateAnimalMotionFromAS(rideable, as_list, cc);
        return;
    }

    if (as_list->invokeSequenceCallback(0x16, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0,
                                        true))
        return;

    const sead::Vector3f* target_pos = mTargetPos_d;
    sead::Vector3f pos;
    cc->getCurrentRigidBodyPosition(&pos);

    sead::Vector3f dir = *target_pos - pos;
    dir.y = 0.0f;
    dir.normalize();
    if (dir.isNan() || dir == sead::Vector3f(0.0f, 0.0f, 0.0f))
        dir = cc->mVelocity;

    f32 angle = sead::Mathf::acos(sead::Mathf::clamp(dir.dot(cc->mVelocity), -1.0f, 1.0f));
    const f32 side = dir.z * cc->mVelocity.x - dir.x * cc->mVelocity.z >= 0.0f ? 1.0f : -1.0f;

    if (angle <= *mFinishAngleRange_s) {
        updateAnimalGear();
        setFinished();
    } else {
        angle = sead::Mathf::clamp(angle, 0.0f, *mRotateAngleMax_s);
        as_list->setObjectValue(1, 0, 0.0f);
        as_list->setObjectValue(2, 0, 0.0f);
        as_list->setObjectValue(9, 0, -sead::Mathf::rad2deg(angle * side));
        updateAnimalMotionFromAS(rideable, as_list, cc);
    }
}

}  // namespace uking::action
