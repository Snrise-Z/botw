#include "Game/Actor/Player/Action/actionPlayerSwimSpinAttack.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

namespace {

/// Commands whose AS events arm the action; the first is the attack button, the second the
/// button that ends the spin early.
constexpr s32 cAttackCommand = 2;
constexpr s32 cFinishCommand = 0x24;

}  // namespace

PlayerSwimSpinAttack::PlayerSwimSpinAttack(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSwimSpinAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x400;
    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x800;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x80;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x80000000;
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SwimAttack", true, -1.0f);

    auto* player = static_cast<uking::act::Player*>(mActor);
    player->decreaseStaminaForActionImpl(*mEnergyDash_s * player->getArmorSwimStaminaRateMaybe());

    static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = false;
    static_cast<uking::act::Player*>(mActor)->mIsWakeBoardStarted = false;
}

void PlayerSwimSpinAttack::leave_() {
    static_cast<uking::act::Player*>(mActor)->mIsSlowTimeRequesterActiveMaybe = false;

    if (auto* body_group =
            static_cast<uking::act::Player*>(mActor)->getPhysics()->findBodyGroupByName(
                uking::act::getStr_Atk())) {
        if (auto* body = body_group->findBodyByHavokName("AtkPlayerBody"))
            body->removeFromWorld();
    }
}

void PlayerSwimSpinAttack::loadParams_() {
    getStaticParam(&mEnergyDash_s, "EnergyDash");
}

// NON_MATCHING: only the stack frame layout differs. The original reserves an extra unused
// stack slot for its locals, so its frame is 16 bytes larger; every instruction and effect is
// otherwise identical.
void PlayerSwimSpinAttack::calc_() {
    static_cast<uking::act::Player*>(mActor)->updateSwimSurfaceTilt();
    static_cast<uking::act::Player*>(mActor)->applyAnimDrivenVelocityToMove();
    static_cast<uking::act::Player*>(mActor)->actionCommon();

    if (mActor->getASList()->isASFinished(0, 0)) {
        setFinished();
        return;
    }

    sead::SafeString event_name;
    if (mActor->getASList()->invokeSequenceCallback(3, &event_name, 0, 0,
                                                    &ksys::as::getASEventForSecondSlot, 0, true)) {
        if (auto* body_group =
                static_cast<uking::act::Player*>(mActor)->getPhysics()->findBodyGroupByName(
                    uking::act::getStr_Atk())) {
            if (auto* body = body_group->findBodyByHavokName("AtkPlayerBody"))
                body->addToWorld();
        }
    } else if (mActor->getASList()->invokeSequenceCallback(
                   3, nullptr, 0, 0, &ksys::as::getASEventForThirdSlot, 0, true)) {
        if (auto* body_group =
                static_cast<uking::act::Player*>(mActor)->getPhysics()->findBodyGroupByName(
                    uking::act::getStr_Atk())) {
            if (auto* body = body_group->findBodyByHavokName("AtkPlayerBody"))
                body->removeFromWorld();
        }
    }

    if (mActor->getASList()->invokeSequenceCallback(0, nullptr, 0, 0,
                                                    &ksys::as::getASEventForFourthSlot, 0, true)) {
        if (uking::isPlayerActionButtonTrig(static_cast<uking::act::Player*>(mActor)->mController,
                                            cAttackCommand) &&
            !static_cast<uking::act::Player*>(mActor)->isStaminaExhaustedImpl())
            static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = true;
    }

    if (mActor->getASList()->invokeSequenceCallback(0, nullptr, 0, 0,
                                                    &ksys::as::getASEventForFourthSlot, 0, true)) {
        if (uking::isPlayerActionButtonTrig(static_cast<uking::act::Player*>(mActor)->mController,
                                            cFinishCommand) &&
            !static_cast<uking::act::Player*>(mActor)->isStaminaExhaustedImpl())
            static_cast<uking::act::Player*>(mActor)->mIsWakeBoardStarted = true;
    }

    if (mActor->getASList()->invokeSequenceCallback(2, nullptr, 0, 0,
                                                    &ksys::as::getASEventForSecondSlot, 0, true))
        mIsASHoldEvent = true;
}

bool PlayerSwimSpinAttack::isChangeable() const {
    return mIsASHoldEvent;
}

}  // namespace uking::action
