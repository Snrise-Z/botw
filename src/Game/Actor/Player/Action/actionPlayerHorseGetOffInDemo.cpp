#include "Game/Actor/Player/Action/actionPlayerHorseGetOffInDemo.h"

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerHorseGetOffInDemo::PlayerHorseGetOffInDemo(const InitArg& arg) : PlayerAction(arg) {}

void PlayerHorseGetOffInDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    if (auto* ride_info = static_cast<uking::act::Player*>(mActor)->getRideInfo()) {
        ride_info->unride();

        if (auto* controller = mActor->getCharacterController())
            controller->addToWorld();
    }

    mActor->clearModelBindInfo(mActor->getModelBindInfo());
}

void PlayerHorseGetOffInDemo::calc_() {
    static_cast<uking::act::Player*>(mActor)->actionCommon();
    setFinished();
}

void PlayerHorseGetOffInDemo::leave_() {}

bool PlayerHorseGetOffInDemo::isChangeable() const {
    return false;
}

}  // namespace uking::action
