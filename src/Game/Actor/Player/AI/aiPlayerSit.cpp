#include "Game/Actor/Player/AI/aiPlayerSit.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

PlayerSit::PlayerSit(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool PlayerSit::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PlayerSit::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* controller = mActor->getCharacterController())
        controller->setMotionType(ksys::act::MotionType::Hover);
    act::enablePlayerGroundCollisions(mActor);

    if (hasPendingChildChange())
        changeChild(mPendingChildIdx);
    else
        changeChild("開始");
}

void PlayerSit::calc_() {
    if (handlePendingChildChange())
        return;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("開始"))
            changeChild("待機");
        else if (isCurrentChild("待機"))
            changeChild("終了");
    }
}

void PlayerSit::leave_() {
    act::disablePlayerGroundCollisions(mActor);

    if (auto* controller = mActor->getCharacterController())
        controller->setMotionType(ksys::act::MotionType::InAir);
}

bool PlayerSit::isFinished() const {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("終了"))
            return true;
    }

    return false;
}

bool PlayerSit::isChangeable() const {
    return false;
}

}  // namespace uking::ai
