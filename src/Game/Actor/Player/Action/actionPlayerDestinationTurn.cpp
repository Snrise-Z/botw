#include "Game/Actor/Player/Action/actionPlayerDestinationTurn.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerDestinationTurn::PlayerDestinationTurn(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: only instruction scheduling and register allocation differ: this build loads the
// actor before the destination components and keeps it in a different scratch register; the yaw
// computation and the riding check are identical.
void PlayerDestinationTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        const f32 dx = *mDestPosX_d;
        const f32 dz = *mDestPosZ_d;
        mDestinationYaw = sead::Mathf::atan2Idx(dx - player->mWaterFallBasePos.x,
                                                dz - player->mWaterFallBasePos.z);
    }

    if (static_cast<uking::act::Player*>(mActor)->isRidingHorse())
        setFinished();
}
void PlayerDestinationTurn::leave_() {}

void PlayerDestinationTurn::loadParams_() {
    getDynamicParam(&mDestPosX_d, "DestPosX");
    getDynamicParam(&mDestPosY_d, "DestPosY");
    getDynamicParam(&mDestPosZ_d, "DestPosZ");
}

void PlayerDestinationTurn::calc_() {
    updateAnimation();

    if (static_cast<uking::act::Player*>(mActor)->setYawMtx(&mDestinationYaw, -1.0f, -1, -1)) {
        if (isAnimFinished())
            setFinished();
    }

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }
    static_cast<uking::act::Player*>(mActor)->actionCommon();
}

// NON_MATCHING: register allocation differs, and getFacingYawIdx returns a plain s32 here, so its
// result is read from a register instead of a hidden return slot. The animation selection, the
// masked yaw difference and the value written to the AS object are identical.
void PlayerDestinationTurn::updateAnimation() {
    auto* player = static_cast<uking::act::Player*>(mActor);
    const bool reached = player->setYawMtx(&mDestinationYaw, -1.0f, -1, -1);
    const sead::SafeString& current_as = mActor->getASList()->getCurrentASName(0, 0);

    if (reached) {
        if (current_as != "DemoWait")
            player->switchToAnimSequenceMaybe("DemoWait", true, -1.0f);
        return;
    }

    if (current_as != "DemoTurn") {
        const u32 facing_yaw = player->getFacingYawIdx();
        mActor->getASList()->setObjectValue(
            6, 0, sead::Mathf::idx2deg((mDestinationYaw - facing_yaw) & uking::act::cYawIdxMask));
        player->switchToAnimSequenceMaybe("DemoTurn", true, -1.0f);
    }
}

bool PlayerDestinationTurn::isChangeable() const {
    return false;
}

bool PlayerDestinationTurn::isAnimFinished() const {
    return true;
}

bool PlayerDestinationTurn::usesPartBind() const {
    return true;
}

}  // namespace uking::action
