#include "Game/Actor/Player/Action/actionPlayerZoraJump.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerZoraJump::PlayerZoraJump(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: the compiler assigns the local vectors to different stack slots and schedules the
// loads and the two water-fall climb speed stores differently. Every computed value and branch is
// identical.
void PlayerZoraJump::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x2;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 |= 0x01000000;
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("Jump", true, -1.0f);

    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    sead::Vector3f target_pos = *mTargetPos_d;
    target_pos.y += *mJumpHeight_s;

    const f32 jump_height = *mJumpHeight_s;
    sead::Vector3f jump_velocity = sead::Vector3f::zero;
    cc->calcJumpVelocity(&jump_velocity, jump_height);

    sead::Vector3f gravity;
    uking::act::getActorGravity(&gravity, mActor);
    gravity *= 0.0011111111f;

    f32 horizontal_speed;
    f32 frame_count;
    uking::act::calcJumpFrameCountAndHorizontalSpeed(
        &horizontal_speed, &frame_count,
        &static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos, &target_pos, &gravity,
        jump_velocity.y / 30.0f);

    if (horizontal_speed > *mJumpSpeedF_s)
        horizontal_speed = *mJumpSpeedF_s;

    auto* player = static_cast<uking::act::Player*>(mActor);
    player->mWaterFallClimbSpeed.value = horizontal_speed;
    player->mWaterFallClimbSpeed.prev_value = horizontal_speed;

    static_cast<uking::act::Player*>(mActor)->mFacingYawIdx = sead::Mathf::atan2Idx(
        target_pos.x - static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.x,
        target_pos.z - static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.z);
    static_cast<uking::act::Player*>(mActor)->setFacingYawIdx(
        &static_cast<uking::act::Player*>(mActor)->mFacingYawIdx);

    cc->setJumping(true);
    cc->setJumpHeight(jump_height);
}

void PlayerZoraJump::calc_() {
    static_cast<uking::act::Player*>(mActor)->actionCommon();

    if (mActor->getVelocity().y <= 0.01f)
        setFinished();
}

void PlayerZoraJump::leave_() {}

bool PlayerZoraJump::isChangeable() const {
    return true;
}

void PlayerZoraJump::loadParams_() {
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::action
