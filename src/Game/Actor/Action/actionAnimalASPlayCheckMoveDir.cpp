#include "Game/Actor/Action/actionAnimalASPlayCheckMoveDir.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

AnimalASPlayCheckMoveDir::AnimalASPlayCheckMoveDir(const InitArg& arg) : ForkAnimalASPlay(arg) {}

AnimalASPlayCheckMoveDir::~AnimalASPlayCheckMoveDir() = default;

bool AnimalASPlayCheckMoveDir::init_(sead::Heap* heap) {
    return ForkAnimalASPlay::init_(heap);
}

void AnimalASPlayCheckMoveDir::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkAnimalASPlay::enter_(params);
}

void AnimalASPlayCheckMoveDir::leave_() {
    ForkAnimalASPlay::leave_();
}

void AnimalASPlayCheckMoveDir::loadParams_() {
    ForkAnimalASPlay::loadParams_();
}

// NON_MATCHING: The compiler places the direction and rotation temporaries in different
// stack slots, changing the frame size and saved register offsets.
void AnimalASPlayCheckMoveDir::calc_() {
    ForkAnimalASPlay::calc_();
    auto* list = mActor->getASList();
    auto* controller = mActor->getCharacterController();
    auto* rideable = mActor->getRideableUnchecked();
    if (!list || !controller || !rideable) {
        setFailed();
        return;
    }
    if (rideable->mFlags.isBitOn(2)) {
        controller->setSpeedScale(1.0f);
        controller->setVelocityScale(0.0f);
        return;
    }

    auto move = list->getAnimDrivenMoveVec();
    sead::Vector3f dir;
    dir.setRotated(mActor->getMtx(), move);
    const f32 length = dir.normalize();
    if (act::checkNavMeshLineOfSightAlongDir(length, mActor, dir, nullptr, 1, nullptr))
        move.set(0.0f, 0.0f, 0.0f);

    sead::Vector3f forward;
    getActorFrontOnGravityPlane(&forward, mActor);
    controller->setRequestedVelocity(forward);
    if (move.x == 0.0f && move.z == 0.0f) {
        controller->setSpeed(0.0f);
        controller->setSpeedScale(1.0f);
        controller->setVelocityScale(0.0f);
    } else if (sead::Mathf::abs(move.z) >= sead::Mathf::abs(move.x)) {
        controller->setSpeed(move.z * 30.0f);
        controller->setSpeedScale(1.0f);
        controller->setVelocityScale(sead::Mathf::clamp(move.x / move.z, -1.0f, 1.0f));
    } else {
        controller->setSpeed(move.x * 30.0f);
        controller->setSpeedScale(sead::Mathf::clamp(move.z / move.x, -1.0f, 1.0f));
        controller->setVelocityScale(1.0f);
    }

    const auto& rotation = list->getAnimDrivenRotVec();
    sead::Matrix34f mtx;
    ksys::util::makeDirMtx(mtx, forward, sead::Vector3f::ey, sead::Vector3f::zero, false);
    sead::Vector3f angular_velocity;
    angular_velocity.setRotated(mtx, rotation);
    controller->setAngularVelocity(angular_velocity);
}

}  // namespace uking::action
