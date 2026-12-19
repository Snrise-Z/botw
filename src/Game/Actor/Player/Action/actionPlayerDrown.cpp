#include "Game/Actor/Player/Action/actionPlayerDrown.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actPlayerRagdollPhysics.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/uiScreenFadeDemo.h"

namespace uking::action {

PlayerDrown::PlayerDrown(const InitArg& arg) : PlayerAction(arg) {}

void PlayerDrown::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x400;
    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x80000000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x80;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x100;
    static_cast<uking::act::Player*>(mActor)->putAwayCurrentEquipment(false, false);

    if (!static_cast<uking::act::Player*>(mActor)->isRagdollActiveMaybe())
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SwimDead", true,
                                                                            -1.0f);

    ksys::snd::searchAndEmitSLink(mActor, "warp", false);

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    if (auto* cc = mActor->getCharacterController())
        cc->setVelocity(sead::Vector3f::zero);

    static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = false;
}

// NON_MATCHING: codegen only. The original sets up the arguments of the two invokeSequenceFunction
// calls in a different order; every call is made with the same arguments.
void PlayerDrown::calc_() {
    if (!static_cast<uking::act::Player*>(mActor)->isRagdollActiveMaybe())
        static_cast<uking::act::Player*>(mActor)->actionCommon();

    if (static_cast<uking::act::Player*>(mActor)->mIsChildActorReady) {
        setFinished();
        return;
    }

    auto* cc = mActor->getCharacterController();

    // The player is only put back on their feet once the fade has been shown.
    if (!sead::DynamicCast<ksys::ui::ScreenFadeDemo>(eui::ScreenMgr::instance()->getScreen(0x45))
             ->isOpened())
        return;

    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x400;

    if (static_cast<uking::act::Player*>(mActor)->isRagdollActiveMaybe()) {
        stopPlayerRagdoll(static_cast<uking::act::Player*>(mActor)->getRagdollPhysics());
        cc->setMotionType(ksys::act::MotionType::InAir);
        cc->setVelocity(sead::Vector3f::zero);
        return;
    }

    static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = true;
    static_cast<uking::act::Player*>(mActor)->mStateFlags &= ~0x400;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags6.setBit(33);
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DamageLStand", true, 0.0f);
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->getASList()->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount,
                                                    0.0f);
        player->getASList()->invokeSequenceFunction(1, 0, &ksys::as::Sequence::setModelEffectAmount,
                                                    0.0f);
    }
    static_cast<uking::act::Player*>(mActor)->addPendingStaminaDeltaMaxStamina();
    static_cast<uking::act::Player*>(mActor)->respawnAtRestartPos();
    cc->setGravityFactor(0.0f);
    setFinished();
}

void PlayerDrown::leave_() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->resetPlayerStateMaybe();
        cc->setGravityFactor(1.0f);
    }

    static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 &= ~0x400000;
    static_cast<uking::act::Player*>(mActor)->mHellType = -1;
}

bool PlayerDrown::isChangeable() const {
    return false;
}

void PlayerDrown::loadParams_() {}

}  // namespace uking::action
