#include "Game/Actor/Player/Action/actionPlayerCleaningAround.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

PlayerCleaningAround::PlayerCleaningAround(const InitArg& arg) : PlayerAction(arg) {}

PlayerCleaningAround::~PlayerCleaningAround() = default;

bool PlayerCleaningAround::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

// NON_MATCHING: pure codegen. Only the numbering of the registers that hold the translation
// components of the matrix passed to setTransform differs; every instruction, stored value and
// call is otherwise identical.
void PlayerCleaningAround::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x100;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x400;

    if (auto* controller = mActor->getCharacterController()) {
        controller->setGravityFactor(0.0f);
        controller->setVelocity(sead::Vector3f::zero);
        controller->setAngularVelocity(sead::Vector3f::zero);
        controller->setRigidBodyState(true, -1);
        controller->setMotionType(ksys::act::MotionType::Hover);
    }

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    if (auto* body_set = mActor->getPhysics()->findBodyGroupByName("Player")) {
        if (auto* cleaning_body = body_set->findBodyByHavokName("Cleaning")) {
            cleaning_body->addToWorld();

            const sead::Vector3f pos = mActor->getMtx().getTranslation();
            sead::Matrix34f transform(1.0f, 0.0f, 0.0f, pos.x, 0.0f, 1.0f, 0.0f, pos.y, 0.0f, 0.0f,
                                      1.0f, pos.z);
            cleaning_body->setTransform(transform);
        }
    }

    static_cast<uking::act::Player*>(mActor)->mActionTimer.reset(*mCleaningTime_s);
}

void PlayerCleaningAround::leave_() {
    if (auto* controller = mActor->getCharacterController()) {
        controller->setGravityFactor(1.0f);
        controller->setRigidBodyState(false, -1);
        controller->setMotionType(ksys::act::MotionType::Normal);
    }
}

void PlayerCleaningAround::loadParams_() {
    getStaticParam(&mCleaningTime_s, "CleaningTime");
}

void PlayerCleaningAround::calc_() {
    auto* player = static_cast<uking::act::Player*>(mActor);
    if (!(player->mActionTimer.value <= sead::Mathf::epsilon())) {
        player->mActionTimer.update();
        return;
    }

    if (auto* body_set = mActor->getPhysics()->findBodyGroupByName("Player")) {
        if (auto* cleaning_body = body_set->findBodyByHavokName("Cleaning")) {
            if (cleaning_body->isAddedToWorld())
                cleaning_body->removeFromWorld();
        }
    }

    setFinished();
}

}  // namespace uking::action
