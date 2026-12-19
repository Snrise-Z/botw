#include "Game/Actor/Player/Action/actionPlayerSuperJumpCharge.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Sound/sndSound.h"

namespace uking::action {

PlayerSuperJumpCharge::PlayerSuperJumpCharge(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSuperJumpCharge::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 4;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 4;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x1000;
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SquatWait", true, -1.0f);

    if (static_cast<uking::act::Player*>(mActor)->mEquipmentTypeName ==
        static_cast<uking::act::Player*>(mActor)->getEquipmentTypeName(1))
        static_cast<uking::act::Player*>(mActor)->playUpperBodyAS("SquatWaitUpper", -1.0f, false);

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    static_cast<uking::act::Player*>(mActor)->mActionTimer.reset(0.0f, 1.0f);
    static_cast<uking::act::Player*>(mActor)->mSuperJumpChargeStartPos =
        static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos;
    static_cast<uking::act::Player*>(mActor)->mSuperJumpChargeState = 0;

    if (static_cast<uking::act::Player*>(mActor)->mPlayerFlags0 & 8) {
        if (static_cast<uking::act::Player*>(mActor)->mEquipmentTypeName !=
            static_cast<uking::act::Player*>(mActor)->getEquipmentTypeName(1))
            static_cast<uking::act::Player*>(mActor)->startUnequipFromNoneOrShield();
    }

    if (auto* controller = mActor->getCharacterController())
        controller->setForm(static_cast<uking::act::Player*>(mActor)->mCrouchingFormIndex);
}

void PlayerSuperJumpCharge::calc_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();

    const f32 dx = static_cast<uking::act::Player*>(mActor)->mSuperJumpChargeStartPos.x -
                   static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.x;
    const f32 dz = static_cast<uking::act::Player*>(mActor)->mSuperJumpChargeStartPos.z -
                   static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.z;
    if (sead::Mathf::sqrt(dx * dx + dz * dz) > 2.0f ||
        static_cast<uking::act::Player*>(mActor)->mSuperJumpChargeStartPos.y -
                static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.y >
            1.1f) {
        setFailed();
        return;
    }

    if (static_cast<uking::act::Player*>(mActor)->mSuperJumpChargeState == 1)
        return;

    if (static_cast<uking::act::Player*>(mActor)->mActionTimer.value > *mChargeTime_s) {
        static_cast<uking::act::Player*>(mActor)->mSuperJumpChargeState = 1;

        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&static_cast<uking::act::Player*>(mActor)->mRitoHeroSoulLink,
                                    &accessor) &&
            accessor.hasProc() && accessor.isStateSleep()) {
            accessor.setProperties(mActor->getMtx(), nullptr, nullptr, nullptr, false, 0, -1);
            // Only the emission matters here; the returned handles are discarded.
            [[maybe_unused]] auto elink = ksys::eft::searchAndEmitELink(mActor, "Kago_Wind");
            [[maybe_unused]] auto slink = ksys::snd::searchAndEmitSLink(mActor, "Kago_Wind", false);
        }
    }

    static_cast<uking::act::Player*>(mActor)->mActionTimer.update();
}

void PlayerSuperJumpCharge::leave_() {
    static_cast<uking::act::Player*>(mActor)->mSuperJumpChargeState = 0;

    if (auto* controller = mActor->getCharacterController())
        controller->setForm(static_cast<uking::act::Player*>(mActor)->mStandingFormIndex);
}

bool PlayerSuperJumpCharge::isChangeable() const {
    return true;
}

void PlayerSuperJumpCharge::loadParams_() {
    getStaticParam(&mChargeTime_s, "ChargeTime");
}

}  // namespace uking::action
