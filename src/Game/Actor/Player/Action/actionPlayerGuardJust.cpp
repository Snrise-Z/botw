#include "Game/Actor/Player/Action/actionPlayerGuardJust.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"

namespace uking::action {

PlayerGuardJust::PlayerGuardJust(const InitArg& arg) : PlayerAction(arg) {}

void PlayerGuardJust::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x10000000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x4000000;
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("GuardJust", true, -1.0f);
}

void PlayerGuardJust::leave_() {
    auto* player = static_cast<uking::act::Player*>(mActor);
    const s32 weapon_idx = uking::act::getPlayerShieldSlotIndex(player);

    ksys::act::WeaponBase::PendingData data;
    // Assigned in the order the original stores the fields.
    data.action_arg = 0;
    data.value = 1.0f;
    data.rate = 1.0f;
    data.dir_type = -1;
    data.flag = false;
    data.attack_flag0 = 1;
    data.attack_flag1 = 1;
    data.attack_flag2 = 0;
    data.attack_flag3 = 1;
    data.attack_flag4 = false;
    data.action = 1;
    uking::ai::setEquippedWeaponPendingData(player, weapon_idx, &data);

    static_cast<uking::act::Player*>(mActor)->mPlayerFlags0 &= ~0x20;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags0 &= ~0x10000;
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }
    static_cast<uking::act::Player*>(mActor)->mJustAvoidTimer.reset(0.0f);
}

void PlayerGuardJust::loadParams_() {
    getStaticParam(&mForceSlowTime_s, "ForceSlowTime");
}

// NON_MATCHING: pure codegen. The compiler keeps the player pointer and the temporary SafeString in
// different registers than the original, so the frame is 32 bytes smaller; the calls, the values
// and the control flow are identical.
void PlayerGuardJust::calc_() {
    static_cast<uking::act::Player*>(mActor)->applyAnimDrivenVelocityToMove();

    if (mActor->getASList()->invokeSequenceCallback(0xe, nullptr, 0, 0,
                                                    &ksys::as::getASEventForSecondSlot, 0, true)) {
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags0 |= 0x20;
    } else if (mActor->getASList()->invokeSequenceCallback(
                   0xe, nullptr, 0, 0, &ksys::as::getASEventForThirdSlot, 0, true)) {
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags0 &= ~0x20;
    }

    sead::SafeString as_name;
    if (mActor->getASList()->invokeSequenceCallback(3, &as_name, 0, 0,
                                                    &ksys::as::getASEventForSecondSlot, 0, true)) {
        uking::ai::startWeaponAttackWithDirMaybe(
            static_cast<uking::act::Player*>(mActor),
            uking::act::getPlayerShieldSlotIndex(static_cast<uking::act::Player*>(mActor)), 0,
            &as_name, nullptr, 1, 1.0f, 1.0f);
    } else if (mActor->getASList()->invokeSequenceCallback(
                   3, nullptr, 0, 0, &ksys::as::getASEventForThirdSlot, 0, true)) {
        ksys::act::WeaponBase::PendingData data;
        data.action = 1;
        data.action_arg = 0;
        data.value = 1.0f;
        data.rate = 1.0f;
        data.dir_type = -1;
        data.flag = false;
        data.attack_flag0 = 1;
        data.attack_flag1 = 1;
        data.attack_flag2 = 0;
        data.attack_flag3 = 1;
        data.attack_flag4 = false;
        uking::ai::setEquippedWeaponPendingData(
            static_cast<uking::act::Player*>(mActor),
            uking::act::getPlayerShieldSlotIndex(static_cast<uking::act::Player*>(mActor)), &data);
    }

    checkASFinishedOrHoldEvent();
    static_cast<uking::act::Player*>(mActor)->actionCommon();
}

bool PlayerGuardJust::isChangeable() const {
    return mIsASHoldEvent;
}

}  // namespace uking::action
