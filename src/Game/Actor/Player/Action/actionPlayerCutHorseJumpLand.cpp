#include "Game/Actor/Player/Action/actionPlayerCutHorseJumpLand.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"

namespace uking::action {

PlayerCutHorseJumpLand::PlayerCutHorseJumpLand(const InitArg& arg) : PlayerAction(arg) {}

void PlayerCutHorseJumpLand::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x1;

    // Landing with life left over plays the horse-riding landing animation; running out of
    // life while landing plays the land damage animation instead.
    if (const s32* life = mActor->getLife()) {
        if (*life <= 0)
            static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("LandDamage", true,
                                                                                -1.0f);
        else
            static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe(
                "CutJumpLandHorseRide", true, -1.0f);
    } else {
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("CutJumpLandHorseRide",
                                                                            true, -1.0f);
    }

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags6.setBit(0);
}

void PlayerCutHorseJumpLand::leave_() {
    auto* player = static_cast<uking::act::Player*>(mActor);
    const s32 weapon_idx = uking::act::getPlayerSwordSlotIndex(player);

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
}

void PlayerCutHorseJumpLand::calc_() {
    if (mActor->getASList()->isASFinished(0, 0)) {
        setFinished();
        return;
    }

    if (mActor->getASList()->invokeSequenceCallback(2, nullptr, 0, 0,
                                                    &ksys::as::getASEventForSecondSlot, 0, true)) {
        static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x8000000;
        mIsASHoldEvent = true;
    }
}

bool PlayerCutHorseJumpLand::isChangeable() const {
    return mIsASHoldEvent;
}

}  // namespace uking::action
