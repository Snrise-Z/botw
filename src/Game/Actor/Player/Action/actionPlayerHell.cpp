#include "Game/Actor/Player/Action/actionPlayerHell.h"

#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actPlayerRagdollPhysics.h"
#include "Game/E3Mgr.h"
#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/uiScreenFadeDemo.h"

namespace uking::action {

PlayerHell::PlayerHell(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: codegen only. The compiler materialises a SafeString temporary for each string
// literal and unrolls the equality loop two bytes at a time, and it lays out the hell-type 0/3
// dispatch with the opposite branch order; the calls, comparisons and stored values are identical.
void PlayerHell::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x80000000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x80;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x100;

    const xlink2::HandleSLink warp_handle = ksys::snd::searchAndEmitSLink(mActor, "warp", false);
    (void)warp_handle;

    if (static_cast<uking::act::Player*>(mActor)->mHellType == 3) {
        const xlink2::HandleSLink handle = ksys::snd::searchAndEmitSLink(mActor, "PV323", false);
        (void)handle;
    } else if (static_cast<uking::act::Player*>(mActor)->mHellType == 0) {
        const xlink2::HandleSLink handle = ksys::snd::searchAndEmitSLink(mActor, "PV318", false);
        (void)handle;
    }

    if (static_cast<uking::act::Player*>(mActor)->mHellType == 2) {
        static_cast<uking::act::Player*>(mActor)->playFaceAS("FaceFallinLava");
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 |= 0x80000000;

        if (static_cast<uking::act::Player*>(mActor)->isSurfingOnGround())
            static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("Dead", true,
                                                                                -1.0f);

        {
            auto* player = static_cast<uking::act::Player*>(mActor);
            player->mWaterFallClimbSpeed.value = 0;
            player->mWaterFallClimbSpeed.prev_value = 0;
        }

        if (auto* cc = mActor->getCharacterController())
            cc->mFlags2.resetBit(3);
    }

    if (*mIsNoDamage_d == 0) {
        if (static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) ==
                "ParaEquipOn" ||
            static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) ==
                "ParaEquipOff" ||
            static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) ==
                "ParashawlGlide" ||
            static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) ==
                "SurfingOn" ||
            static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) ==
                "SurfingAir")
            static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("Fall", true,
                                                                                -1.0f);
    } else {
        if (static_cast<uking::act::Player*>(mActor)->isSurfingOnGround()) {
            static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DemoWait", true,
                                                                                -1.0f);
            auto* player = static_cast<uking::act::Player*>(mActor);
            player->mWaterFallClimbSpeed.value = 0;
            player->mWaterFallClimbSpeed.prev_value = 0;
        }
    }

    static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = false;
}

void PlayerHell::leave_() {
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 &= ~0x80000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 &= ~0x400000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 &= ~0x80000000;

    if (uking::E3Mgr::instance() && uking::E3Mgr::instance()->is2017Demo() &&
        uking::StageInfo::isMainField() && static_cast<uking::act::Player*>(mActor)->mHellType == 0)
        uking::E3Mgr::instance()->setIsRidDemo(true);

    static_cast<uking::act::Player*>(mActor)->mHellType = -1;

    if (static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(3, 0) ==
        "FaceFallinLava")
        static_cast<uking::act::Player*>(mActor)->playFaceAS("FaceDefault");

    if (auto* cc = mActor->getCharacterController()) {
        cc->mFlags2.setBit(3);
        cc->resetPlayerStateMaybe();
        cc->setGravityFactor(1.0f);
        cc->setMotionType(ksys::act::MotionType::Normal);
    }
}

void PlayerHell::loadParams_() {
    getDynamicParam(&mIsNoDamage_d, "IsNoDamage");
}

// NON_MATCHING: codegen only. The original reads the 1.8f water depth limit from a global
// constant object, whereas our compiler encodes the literal directly, so the function is one
// instruction shorter; all conditions, calls and stored values are identical.
void PlayerHell::calc_() {
    if (!static_cast<uking::act::Player*>(mActor)->isRagdollActiveMaybe())
        static_cast<uking::act::Player*>(mActor)->actionCommon();

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mStateLock.lock();
        player->mStateFlags2 |= 0x8;
        player->mStateLock.unlock();
    }

    if (static_cast<uking::act::Player*>(mActor)->mIsChildActorReady) {
        setFinished();
        return;
    }

    auto* cc = mActor->getCharacterController();

    if (static_cast<uking::act::Player*>(mActor)->isSurfingOnGround()) {
        if (static_cast<uking::act::Player*>(mActor)->mHellType == 2) {
            if (cc->mWaterDepth < 1.8f &&
                static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) !=
                    "Dead") {
                static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("Dead", true,
                                                                                    -1.0f);
                auto* player = static_cast<uking::act::Player*>(mActor);
                player->mWaterFallClimbSpeed.value = 0;
                player->mWaterFallClimbSpeed.prev_value = 0;
            }
        } else if (static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) !=
                       "Wait" &&
                   static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) !=
                       "Dead" &&
                   static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) !=
                       "DamageLStand" &&
                   static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) !=
                       "SlippingDown") {
            auto* player = static_cast<uking::act::Player*>(mActor);
            player->mWaterFallClimbSpeed.value = 0;
            player->mWaterFallClimbSpeed.prev_value = 0;
            cc->setVelocity(sead::Vector3f::zero);
            static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SlippingDown",
                                                                                true, -1.0f);
            uking::act::startPlayerRollingRagdoll(
                static_cast<uking::act::Player*>(mActor)->getRagdollPhysics(), sead::Vector3f::zero,
                sead::Vector3f::zero, false);
        }
    }

    if (!sead::DynamicCast<ksys::ui::ScreenFadeDemo>(eui::ScreenMgr::instance()->getScreen(0x45))
             ->isOpened())
        return;

    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x400;

    if (static_cast<uking::act::Player*>(mActor)->isRagdollActiveMaybe()) {
        uking::act::stopPlayerRagdoll(
            static_cast<uking::act::Player*>(mActor)->getRagdollPhysics());
        cc->setMotionType(ksys::act::MotionType::InAir);
        cc->setVelocity(sead::Vector3f::zero);
        cc->setGravityFactor(0.0f);
        cc->setMotionType(ksys::act::MotionType::Hover);
        return;
    }

    static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = true;

    if (*mIsNoDamage_d == 0) {
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags6.setBit(33);
        static_cast<uking::act::Player*>(mActor)->getASList()->setObjectValue(9, 0, 0.0f);
        static_cast<uking::act::Player*>(mActor)->getASList()->resetAllSequences();
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DamageLStand", true,
                                                                            0.0f);
    } else {
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("Wait", true, 0.0f);
    }

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->getASList()->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount,
                                                    0.0f);
        player->getASList()->invokeSequenceFunction(1, 0, &ksys::as::Sequence::setModelEffectAmount,
                                                    0.0f);
    }
    static_cast<uking::act::Player*>(mActor)->respawnAtRestartPos();
    cc->setGravityFactor(0.0f);

    setFinished();
}

bool PlayerHell::isChangeable() const {
    return false;
}

}  // namespace uking::action
