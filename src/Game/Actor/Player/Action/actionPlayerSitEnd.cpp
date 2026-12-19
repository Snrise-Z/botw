#include "Game/Actor/Player/Action/actionPlayerSitEnd.h"

#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerSitEnd::PlayerSitEnd(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSitEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SitDownEd", true, -1.0f);
    if (auto* cc = mActor->getCharacterController())
        cc->setGravityFactor(0.0f);
}

void PlayerSitEnd::leave_() {
    if (auto* cc = mActor->getCharacterController())
        cc->setGravityFactor(1.0f);
}

bool PlayerSitEnd::isChangeable() const {
    return false;
}

void PlayerSitEnd::calc_() {
    static_cast<uking::act::Player*>(mActor)->applyAnimDrivenVelocityToCharController(
        sead::Vector3f::zero);

    if (mActor->getASList()->isASFinished(0, 0))
        setFinished();
}

}  // namespace uking::action
