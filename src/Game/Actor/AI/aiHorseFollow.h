#pragma once

#include <math/seadVector.h>
#include "Game/Actor/actWildHorseMgr.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class HorseFollow : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HorseFollow, ksys::act::ai::Ai)
public:
    explicit HorseFollow(const InitArg& arg);
    ~HorseFollow() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void calcFollowPos(sead::Vector3f* out, const sead::Vector3f& self_pos,
                               const sead::Vector3f& target_pos, const sead::Vector3f& target_vel,
                               const sead::Vector3f& self_dir);
    virtual f32 updateFollowState();
    virtual bool shouldStopOnChildEnd();
    virtual bool shouldPassTargetPos();
    /// Returns the local offset the follower should keep from the target, or the static parameter
    /// if the actor has no actor-specific offset.
    virtual const sead::Vector3f* getSelfPositionOffsetLocal();

    // static_param at offset 0x38
    const float* mDistanceSuccessEnd_s{};
    // static_param at offset 0x40
    const float* mDistanceMovingToward_s{};
    // static_param at offset 0x48
    const float* mDistanceRequestingPath_s{};
    // static_param at offset 0x50
    const float* mDistanceGivingUp_s{};
    // static_param at offset 0x58
    const float* mDistanceThresholdCry_s{};
    // static_param at offset 0x60
    const float* mDistanceCheckAvoidance_s{};
    // static_param at offset 0x68
    const float* mTargetVelocitySuccessEnd_s{};
    // static_param at offset 0x70
    const float* mUpdateTargetPosFrames_s{};
    // static_param at offset 0x78
    const float* mUpdateTargetPosFramesNear_s{};
    // static_param at offset 0x80
    const float* mSuccessEndDelays_s{};
    // static_param at offset 0x88
    const float* mSideDistance_s{};
    // static_param at offset 0x90
    const float* mTargetVelocityDistanceSec_s{};
    // static_param at offset 0x98
    const bool* mIsAvoidNavMeshActor_s{};
    // static_param at offset 0xa0
    const bool* mIsTargetPosEqualToLeaderPos_s{};
    // static_param at offset 0xa8
    const bool* mCanIgnorePlayer_s{};
    // static_param at offset 0xb0
    const sead::Vector3f* mSelfPositionOffsetLocal_s{};
    // dynamic_param at offset 0xb8
    float* mDistanceKept_d{};
    // dynamic_param at offset 0xc0
    ksys::act::BaseProcLink* mTargetActor_d{};

private:
    enum class Flag : u8 {
        StopOnLeave = 1 << 0,
        EnabledIgnorePlayer = 1 << 1,
        FollowingLeader = 1 << 2,
    };

    f32 mUpdateTargetPosTimer{};
    /// Negative until the conditions for ending the follow have been met.
    f32 mSuccessEndTimer{};
    f32 mPrevDistanceSq{};
    // 0xd4: index of the entry this AI added to the nav mesh target list, or -1.
    s32 mNavMeshTargetIdx = -1;
    // 0xd8: entry used to request a movement slot from the wild horse manager.
    uking::act::WildHorseMgr::Entry mEntry;
    // 0xda
    sead::TypedBitFlag<Flag> mFlags;
};
KSYS_CHECK_SIZE_NX150(HorseFollow, 0xe0);

}  // namespace uking::ai
