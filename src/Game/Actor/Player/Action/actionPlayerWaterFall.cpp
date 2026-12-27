#include "Game/Actor/Player/Action/actionPlayerWaterFall.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerWaterFall::PlayerWaterFall(const InitArg& arg) : PlayerAction(arg) {}

PlayerWaterFall::~PlayerWaterFall() = default;

void PlayerWaterFall::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerWaterFall::leave_() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->setMotionType(ksys::act::MotionType::InAir);
        cc->mFlags2.resetBit(17);
    }
}

bool PlayerWaterFall::isChangeable() const {
    return false;
}

void PlayerWaterFall::loadParams_() {
    getStaticParam(&mSpeedClimb_s, "SpeedClimb");
    getDynamicParam(&mRailPtr_d, "RailPtr");
    getDynamicParam(&mFrontDir_d, "FrontDir");
}

void PlayerWaterFall::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
