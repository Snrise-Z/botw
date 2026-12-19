#include "Game/Actor/Player/Action/actionPlayerSideStepLand.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

namespace {

/// The do command the player is shown while the landing can still be cancelled.
constexpr s32 cStepLandDoCommand = 0x4e;

/// The action id of the button that cancels the landing.
constexpr s32 cCancelLandingActionId = 2;

/// The value the just-avoid timer is set to when the window is open.
constexpr f32 cJustAvoidWindowOpenTime = 9999.0f;

}  // namespace

PlayerSideStepLand::PlayerSideStepLand(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: Player::getFacingYawIdx hands its result back through a hidden return slot in
// the original, while the declaration this file uses returns a plain s32; the rest matches.
void PlayerSideStepLand::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x10000000;
    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x1;
    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x8000000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x4;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x1000000;

    if (static_cast<uking::act::Player*>(mActor)->mPlayerFlags0 & 0x100) {
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x2000000;
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x10000000;
    }

    if (static_cast<uking::act::Player*>(mActor)->mFlags & 0x20000)
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags7 |= 0x4;

    // The upper-body variant is used while the player is carrying something.
    const char* as_name = "StepLand";
    if ((static_cast<uking::act::Player*>(mActor)->mPlayerFlags & 0x100) &&
        !static_cast<uking::act::Player*>(mActor)->mIsCarryingActor)
        as_name = "StepLandLower";
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe(as_name, true, -1.0f);

    static_cast<uking::act::Player*>(mActor)->mIsWakeBoardStarted =
        static_cast<uking::act::Player*>(mActor)->mAngleIdxQuadrant > 1;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags6.setBit(0);
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }
    static_cast<uking::act::Player*>(mActor)->mFacingYawIdx =
        static_cast<uking::act::Player*>(mActor)->getFacingYawIdx();
    static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = false;
    static_cast<uking::act::Player*>(mActor)->mMtxOffsetY = 0.0f;

    if (static_cast<uking::act::Player*>(mActor)->mPlayerFlags0 & 0x200)
        static_cast<uking::act::Player*>(mActor)->mJustAvoidTimer.reset(cJustAvoidWindowOpenTime);
}

void PlayerSideStepLand::leave_() {
    static_cast<uking::act::Player*>(mActor)->mJustAvoidTimer.reset(0.0f);
}

bool PlayerSideStepLand::isChangeable() const {
    return mIsASHoldEvent;
}

// NON_MATCHING: Player::getFacingYawIdx hands its result back through a hidden return slot in
// the original, while the declaration this file uses returns a plain s32, which also changes how
// the angle index is masked; the remaining difference is register allocation.
void PlayerSideStepLand::calc_() {
    if (static_cast<uking::act::Player*>(mActor)->mPlayerFlags0 & 0x200) {
        static_cast<uking::act::Player*>(mActor)->mDoCommand = cStepLandDoCommand;
        ksys::act::Attention::instance()->setAttentionTarget(
            &static_cast<uking::act::Player*>(mActor)->mAttentionTargetLink);
    }

    if (static_cast<uking::act::Player*>(mActor)->mHasEnemyAttentionTarget &&
        static_cast<uking::act::Player*>(mActor)->mIsWakeBoardStarted) {
        // Face the actor the attention system points at.
        sead::Vector3f target_pos = sead::Vector3f::zero;
        if (!ksys::act::Attention::instance()->isAttentionTargetSlotEmpty(
                ksys::act::AttPriorityType::Enemy)) {
            ksys::act::ActorLinkConstDataAccess accessor;
            if (ksys::act::Attention::instance()->getAttentionTargetActor(
                    ksys::act::AttPriorityType::Enemy, 0, &accessor)) {
                target_pos = accessor.getActorMtx().getTranslation();
            }
        }

        const f32 dx = target_pos.x - static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.x;
        const f32 dz = target_pos.z - static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.z;
        // The radian angle is converted to an angle index; the conversion goes through a 64-bit
        // integer so that negative angles wrap around instead of being clamped to zero.
        const f32 angle = sead::Mathf::atan2(dx, dz);
        const u32 yaw_idx =
            static_cast<u32>(static_cast<s64>(angle * (0x80000000u / sead::Mathf::pi())));
        static_cast<uking::act::Player*>(mActor)->setFacingYawIdx(&yaw_idx);
        static_cast<uking::act::Player*>(mActor)->mFacingYawIdx =
            (static_cast<uking::act::Player*>(mActor)->getFacingYawIdx() +
             static_cast<uking::act::Player*>(mActor)->mFacingYawOffset) &
            uking::act::cYawIdxMask;
    }

    if (!(static_cast<uking::act::Player*>(mActor)->mPlayerFlags0 & 0x100)) {
        static_cast<uking::act::Player*>(mActor)->updateWeaponThrow();
        static_cast<uking::act::Player*>(mActor)->tryEquipBow(false);
    }

    if ((static_cast<uking::act::Player*>(mActor)->mPlayerFlags & 0x100) &&
        !static_cast<uking::act::Player*>(mActor)->mIsCarryingActor)
        static_cast<uking::act::Player*>(mActor)->rotateYawTowardsDir();

    if (static_cast<uking::act::Player*>(mActor)->isBowEquipmentType()) {
        static_cast<uking::act::Player*>(mActor)->updateBowAimChargeShoot(false);
        if (uking::act::playerIsReloadingOrChargingOrShootingBow(mActor))
            static_cast<uking::act::Player*>(mActor)->rotateYawTowardsDir();
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();

    if (uking::isPlayerActionButtonTrig(static_cast<uking::act::Player*>(mActor)->mController,
                                        cCancelLandingActionId))
        static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = true;

    if (mActor->getASList()->isASFinished(0, 0)) {
        setFinished();
        return;
    }

    if (mActor->getASList()->invokeSequenceCallback(2, nullptr, 0, 0,
                                                    &ksys::as::getASEventForSecondSlot, 0, true)) {
        if (static_cast<uking::act::Player*>(mActor)->mPlayerFlags0 & 0x300) {
            setFailed();
            return;
        }
        mIsASHoldEvent = true;
    }

    static_cast<uking::act::Player*>(mActor)->cancelShieldEquipOnLand();
}

}  // namespace uking::action
