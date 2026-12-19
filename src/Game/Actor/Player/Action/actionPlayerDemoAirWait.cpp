#include "Game/Actor/Player/Action/actionPlayerDemoAirWait.h"

#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

namespace {

/// Resets the model effect amount of the two animation sequences the player uses while the
/// paraglider is out.
void resetModelEffectAmount(uking::act::Player* player) {
    player->getASList()->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount,
                                                0.0f);
    player->getASList()->invokeSequenceFunction(1, 0, &ksys::as::Sequence::setModelEffectAmount,
                                                0.0f);
}

}  // namespace

PlayerDemoAirWait::PlayerDemoAirWait(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: the original loads the actor pointer once right after the isOnLadder() call and
// reuses that value for the first statement of both the ladder and the non-ladder branches; this
// build reloads it in each branch instead. The logic is identical.
void PlayerDemoAirWait::enter_(ksys::act::ai::InlineParamPack* params) {
    const bool paraglider_out = static_cast<uking::act::Player*>(mActor)->isParagliderOut();

    PlayerAction::enter_(params);

    if (paraglider_out)
        static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x8000;

    if (auto* controller = mActor->getCharacterController()) {
        controller->setMotionType(ksys::act::MotionType::Hover);
        controller->setVelocity(sead::Vector3f::zero);
    }

    static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = false;

    if (static_cast<uking::act::Player*>(mActor)->isShootingBow()) {
        setFinished();
        return;
    }

    static_cast<uking::act::Player*>(mActor)->putAwayCurrentEquipment(false, false);

    if (static_cast<uking::act::Player*>(mActor)->mStateFlags & 0x80000000) {
        resetModelEffectAmount(static_cast<uking::act::Player*>(mActor));
        static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = true;
    } else if (static_cast<uking::act::Player*>(mActor)->isOnLadder()) {
        if (mActor->getASList()->getCurrentASName(0, 0) != "LadderWait") {
            if (mActor->getASList()->getCurrentASName(0, 0) == "LadderMove") {
                static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("LadderWait",
                                                                                    true, -1.0f);
            } else {
                resetModelEffectAmount(static_cast<uking::act::Player*>(mActor));
            }
        }
        static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = true;
    } else {
        if (auto* actor = sead::DynamicCast<ksys::act::Actor>(
                static_cast<uking::act::Player*>(mActor)->mParagliderLink.getProc(nullptr,
                                                                                  nullptr))) {
            actor->wakeUp(ksys::act::BaseProc::SleepWakeReason::Normal);
        }

        if (static_cast<uking::act::Player*>(mActor)->isParagliderOut()) {
            if (static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) !=
                    "ParashawlGlide" &&
                static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) !=
                    "ParaEquipOn") {
                static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe(
                    "ParashawlGlide", true, -1.0f);
            }
        } else {
            static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x8000;
            static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("ParaEquipOn", true,
                                                                                -1.0f);
        }
    }

    setFinished();
}

void PlayerDemoAirWait::leave_() {
    if (auto* controller = mActor->getCharacterController())
        controller->setMotionType(ksys::act::MotionType::InAir);
}

void PlayerDemoAirWait::calc_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }
    static_cast<uking::act::Player*>(mActor)->actionCommon();

    if (static_cast<uking::act::Player*>(mActor)->mIsChildActorReady)
        return;

    if (static_cast<uking::act::Player*>(mActor)->isShootingBow()) {
        if (!static_cast<uking::act::Player*>(mActor)->getASList()->isASFinished(1, 1))
            return;

        static_cast<uking::act::Player*>(mActor)->stopUpperBodyAS(true);
        if (auto* actor = sead::DynamicCast<ksys::act::Actor>(
                static_cast<uking::act::Player*>(mActor)->mParagliderLink.getProc(nullptr,
                                                                                  nullptr))) {
            actor->wakeUp(ksys::act::BaseProc::SleepWakeReason::Normal);
        }
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("ParaEquipOn", true,
                                                                            -1.0f);
        static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x8000;
        return;
    }

    if (static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) ==
        "ParaEquipOn") {
        if (static_cast<uking::act::Player*>(mActor)->getASList()->isASFinished(0, 0))
            static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("ParashawlGlide",
                                                                                true, -1.0f);
    }
}

bool PlayerDemoAirWait::isChangeable() const {
    return false;
}

}  // namespace uking::action
