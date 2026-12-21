#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class FlyMoveToTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(FlyMoveToTarget, ksys::act::ai::Ai)
public:
    explicit FlyMoveToTarget(const InitArg& arg);
    ~FlyMoveToTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Writes the target position, with the height offset applied, to @a out.
    void calcTargetPos(sead::Vector3f* out) const {
        *out = *mTargetPos_d;
        out->y += *mOffsetHeight_s;
    }

    /// Returns the target position, with the height offset applied.
    sead::Vector3f getTargetPos() const {
        sead::Vector3f pos;
        calcTargetPos(&pos);
        return pos;
    }

    /// Returns the distance between the actor and the target position.
    f32 calcDistanceToTargetPos() const {
        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        sead::Vector3f target_pos;
        calcTargetPos(&target_pos);
        return (actor_pos - target_pos).length();
    }

    /// Returns the waypoint the actor is currently moving towards.
    sead::Vector3f& getCurrentWaypoint() {
        if (mWaypointNum == 0)
            return mWaypoints[0];
        s32 idx = mWaypointStart;
        if (idx >= mWaypointCapacity)
            idx -= mWaypointCapacity;
        return mWaypoints[idx];
    }

    /// Returns the most recently added waypoint.
    sead::Vector3f& getLastWaypoint() {
        if (mWaypointNum < 1)
            return mWaypoints[0];
        s32 idx = mWaypointNum - 1;
        idx += mWaypointStart;
        if (idx >= mWaypointCapacity)
            idx -= mWaypointCapacity;
        return mWaypoints[idx];
    }

    /// Selects the movement child that fits the current situation.
    void selectMoveChild();
    /// Adds the target position to the waypoint ring buffer when the actor has to fly around an
    /// obstacle.
    void updateWaypoints();
    void changeToTargetPosMove();
    void changeToWaypointMove();
    void changeToLongRangeMoveChild();
    void changeToNavMeshMove();
    /// Switches to the descent child, which descends to @a target_height.
    void changeToDescend(f32 target_height);

    // static_param at offset 0x38
    const int* mMoveFailCount_s{};
    // static_param at offset 0x40
    const float* mFarDist_s{};
    // static_param at offset 0x48
    const float* mOutDist_s{};
    // static_param at offset 0x50
    const float* mOffsetHeight_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};

    // 0x60: ring buffer of the waypoints the actor flies through when the direct path is blocked
    sead::Vector3f* mWaypoints = mWaypointBuffer;
    // 0x68: number of entries the waypoint ring buffer can hold
    s32 mWaypointCapacity = 3;
    // 0x6c: index of the oldest waypoint in the ring buffer
    s32 mWaypointStart = 0;
    // 0x70: number of waypoints currently stored in the ring buffer
    s32 mWaypointNum = 0;
    // 0x74
    sead::Vector3f mWaypointBuffer[3];
    // 0x98: the target position with the height offset applied
    sead::Vector3f mTargetPos;
    // 0xa4: whether the actor currently has an unobstructed path to the target position
    bool mTargetPosReachable = false;
    // 0xa8: time since the waypoints were last updated
    ksys::Timer mTimer;
    // 0xb4: number of times moving to the target position failed in a row
    s32 mFailCount = 0;
};
KSYS_CHECK_SIZE_NX150(FlyMoveToTarget, 0xb8);

}  // namespace uking::ai
