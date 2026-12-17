#include "Game/Actor/Player/Action/actionPlayerDestinationMove.h"

#include "Game/Actor/Player/actPlayer.h"

namespace uking::action {

PlayerDestinationMove::PlayerDestinationMove(const InitArg& arg) : PlayerGuidedMove(arg) {}

// NON_MATCHING: only instruction scheduling and register allocation differ: this build loads
// the actor before the last destination component and schedules the subtractions differently; the
// subtracted values and the tail call are identical.
void PlayerDestinationMove::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* player = static_cast<uking::act::Player*>(mActor);
    const f32 dx = *mDestPosX_d - player->mWaterFallBasePos.x;
    const f32 dy = *mDestPosY_d - player->mWaterFallBasePos.y;
    const f32 dz = *mDestPosZ_d - player->mWaterFallBasePos.z;
    mTargetPos.x = dx;
    mTargetPos.y = dy;
    mTargetPos.z = dz;

    PlayerGuidedMove::enter_(params);
}

// NON_MATCHING: only instruction scheduling differs: this build stores each component as it is
// loaded instead of grouping the three stores; the values and the returned flag are identical.
bool PlayerDestinationMove::getTargetPos(sead::Vector3f* pos) {
    pos->x = *mDestPosX_d;
    pos->y = *mDestPosY_d;
    pos->z = *mDestPosZ_d;
    return true;
}

bool PlayerDestinationMove::isChangeable() const {
    return false;
}

void PlayerDestinationMove::leave_() {
    PlayerGuidedMove::leave_();
}

void PlayerDestinationMove::loadParams_() {
    PlayerGuidedMove::loadParams_();
    getDynamicParam(&mDestPosX_d, "DestPosX");
    getDynamicParam(&mDestPosY_d, "DestPosY");
    getDynamicParam(&mDestPosZ_d, "DestPosZ");
}

void PlayerDestinationMove::calc_() {
    PlayerGuidedMove::calc_();
}

}  // namespace uking::action
