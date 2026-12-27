#include "Game/Actor/Player/Action/actionPlayerSwimDash.h"

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

namespace {

void stopUpwardMotion(ksys::act::Actor* actor) {
    if (auto* cc = actor->getCharacterController()) {
        auto velocity = cc->getVelocity();
        if (velocity.y > 0.0f) {
            velocity.y = 0.0f;
            cc->setVelocity(velocity);
        }
    }
}

}  // namespace

PlayerSwimDash::PlayerSwimDash(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: Combining the five state bits into two masks eliminates three player reloads.
void PlayerSwimDash::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->mStateFlags |= 0x400 | 0x800 | 0x10;
    getPlayer()->mPlayerFlags4 |= 0x80 | 0x80000000;
    getPlayer()->switchToAnimSequenceMaybe("SwimDash", true, -1.0f);

    auto* player = getPlayer();
    player->decreaseStaminaForActionImpl(*mEnergyDash_s * player->getArmorSwimStaminaRateMaybe());
    getPlayer()->mIsChildActorReady = false;
    getPlayer()->mIsWakeBoardStarted = false;
}

void PlayerSwimDash::leave_() {
    getPlayer()->mIsSlowTimeRequesterActiveMaybe = false;
    stopUpwardMotion(mActor);
}

void PlayerSwimDash::loadParams_() {
    getStaticParam(&mEnergyDash_s, "EnergyDash");
}

void PlayerSwimDash::calc_() {
    getPlayer()->updateSwimSurfaceTilt();
    stopUpwardMotion(mActor);
    getPlayer()->applyAnimDrivenVelocityToMove();
    getPlayer()->actionCommon();

    if (mActor->getASList()->isASFinished(0, 0)) {
        setFinished();
        return;
    }

    const auto canQueueCommand = [this](s32 command) {
        return mActor->getASList()->invokeSequenceCallback(
                   0, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0, true) &&
               isPlayerActionButtonTrig(getPlayer()->mController, command) &&
               !getPlayer()->isStaminaExhaustedImpl();
    };
    if (canQueueCommand(2))
        getPlayer()->mIsChildActorReady = true;
    if (canQueueCommand(0x24))
        getPlayer()->mIsWakeBoardStarted = true;

    if (mActor->getASList()->invokeSequenceCallback(2, nullptr, 0, 0,
                                                    &ksys::as::getASEventForSecondSlot, 0, true))
        mIsASHoldEvent = true;
}

bool PlayerSwimDash::isChangeable() const {
    return mIsASHoldEvent;
}

}  // namespace uking::action
