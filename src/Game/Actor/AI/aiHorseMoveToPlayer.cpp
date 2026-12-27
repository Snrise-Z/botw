#include "Game/Actor/AI/aiHorseMoveToPlayer.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

HorseMoveToPlayer::HorseMoveToPlayer(const InitArg& arg) : HorseFollow(arg) {}

HorseMoveToPlayer::~HorseMoveToPlayer() = default;

bool HorseMoveToPlayer::init_(sead::Heap* heap) {
    return HorseFollow::init_(heap);
}

void HorseMoveToPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseFollow::enter_(params);
}

void HorseMoveToPlayer::leave_() {
    HorseFollow::leave_();
}

void HorseMoveToPlayer::loadParams_() {
    HorseFollow::loadParams_();
    getStaticParam(&mDistanceSuccessEndIfInterrupted_s, "DistanceSuccessEndIfInterrupted");
    getStaticParam(&mDistanceResetGearInput_s, "DistanceResetGearInput");
}

void HorseMoveToPlayer::calcFollowPos(sead::Vector3f* out, const sead::Vector3f& self_pos,
                                      const sead::Vector3f& target_pos,
                                      const sead::Vector3f& target_velocity,
                                      const sead::Vector3f& self_dir) {
    HorseFollow::calcFollowPos(out, self_pos, target_pos, target_velocity, self_dir);
    // Undo HorseFollow's velocity prediction when the player is riding.
    const f32 seconds = *mTargetVelocityDistanceSec_s;
    if (seconds > 0.0f) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(mTargetActor_d, &accessor) &&
            ksys::act::isRidingActor(&accessor)) {
            out->setScaleAdd(-30.0f * seconds, target_velocity, *out);
        }
    }
}

// NON_MATCHING: The flag test exchanges the two operands of the bitwise AND.
bool HorseMoveToPlayer::shouldStopOnChildEnd() {
    return mFollowFlags.isOffBit(FollowFlag(FollowFlag::PreserveInitialPath));
}

// NON_MATCHING: The flag test exchanges the two operands of the bitwise AND.
bool HorseMoveToPlayer::shouldPassTargetPos() {
    return mFollowFlags.isOffBit(FollowFlag(FollowFlag::PreserveInitialPath));
}

}  // namespace uking::ai
