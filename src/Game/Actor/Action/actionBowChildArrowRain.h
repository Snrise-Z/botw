#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/actSiteBossChildActors.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class BowChildArrowRain : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BowChildArrowRain, ksys::act::ai::Action)
public:
    explicit BowChildArrowRain(const InitArg& arg);
    ~BowChildArrowRain() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override;

    /// The number of arrows that the action launches one after another during a rain.
    static constexpr s32 cNumRainArrows = 5;

protected:
    /// How far the action has progressed.
    enum class State : s32 {
        /// The rain area is moved towards the target; no arrows are launched yet.
        Moving = 0,
        /// The rain has started: the area keeps moving while the arrows are reflected.
        Opening = 1,
        /// The rain has ended; the action waits for the launched arrows to disappear.
        Finished = 2,
    };

    /// The state of one arrow rain child actor. Written by updateChildArrowApproachFlags, read by
    /// reflectChildArrows and updated when the action launches the child's arrow.
    struct ChildArrowState {
        /// Set for one frame when the child arrow starts approaching the action's actor.
        /* 0x00 */ bool mIsNewlyApproaching{};
        /// Whether the child arrow was approaching on the previous frame.
        /* 0x01 */ bool mIsApproaching{};
    };

    /// The payload of the "Reflect" message that is sent to an arrow rain child actor.
    struct ChildArrowShotInfo {
        /// Whether the child arrow that the message is sent to was found.
        /* 0x00 */ bool mIsChildAlive{};
        /// Position of the child arrow.
        /* 0x04 */ sead::Vector3f mChildPos;
        /// Position the child arrow should be launched from.
        /* 0x10 */ sead::Vector3f mLaunchPos;
        /// Position the child arrow should be aimed at.
        /* 0x1c */ sead::Vector3f mTargetPos;
    };
    KSYS_CHECK_SIZE_NX150(ChildArrowShotInfo, 0x28);

    void calc_() override;

    /// Updates which arrow rain children are approaching the action's actor.
    void updateChildArrowApproachFlags();
    /// Writes the position of the next live child device to @a out_pos.
    /// @return whether a live child device was found.
    bool getNextLiveChildDevicePos(sead::Vector3f* out_pos);
    /// Launches the arrow of the arrow rain child at @a index towards @a pos.
    void launchChildArrow(const sead::Vector3f& pos, s32 index);
    /// Updates the position of the rain area and writes it to @a out_pos.
    void calcMovePos(sead::Vector3f* out_pos);
    /// Moves the action's actor to the rain area at @a pos.
    void updateBodyTransform(const sead::Vector3f& pos, bool is_open);
    /// Sends the "Reflect" message to every arrow rain child that is approaching.
    void reflectChildArrows();
    /// @return whether every arrow rain child actor is gone.
    bool areAllChildArrowsGone();
    /// Fills in @a info for the child whose arrow is being reflected.
    void setupChildArrowShotInfo(ChildArrowShotInfo* info);

    // static_param at offset 0x20
    const int* mRainMax_s{};
    // static_param at offset 0x28
    const float* mMoveSpeed_s{};
    // static_param at offset 0x30
    const float* mMoveHeight_s{};
    // static_param at offset 0x38
    const float* mWaitTime_s{};
    // static_param at offset 0x40
    const float* mMoveCountNum_s{};
    // static_param at offset 0x48
    const float* mMoveRange_s{};
    // static_param at offset 0x50
    const float* mMoveOffsetBase_s{};
    // static_param at offset 0x58
    const float* mRotateRate_s{};
    // static_param at offset 0x60
    const float* mRotateStepMax_s{};
    // static_param at offset 0x68
    const float* mAngleToTarget_s{};
    // static_param at offset 0x70
    const float* mTargetOffsetBase_s{};
    // static_param at offset 0x78
    const float* mRainScale_s{};
    // static_param at offset 0x80
    const float* mToTargetTime_s{};
    // dynamic_param at offset 0x88
    int* mID_d{};
    // dynamic_param at offset 0x90
    float* mXRotateAngle_d{};
    // dynamic_param at offset 0x98
    bool* mIsIgnoreHightOffset_d{};
    // dynamic_param at offset 0xa0
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0xa8
    sead::Vector3f* mMoveTargetPos_d{};
    // dynamic_param at offset 0xb0
    ksys::act::BaseProcLink* mParentActor_d{};

    // 0xb8: how far the action has progressed
    State mState = State::Moving;
    // 0xbc: angle in radians that the rotation of the rain area is eased towards
    f32 mMoveAngle = 0;
    // 0xc0: angle in radians the offset of the rain area is rotated by
    f32 mRotateAngle = 0;
    // 0xc4: current speed of the rain area
    f32 mMoveSpeed = 0;
    // 0xc8: random horizontal offset of the rain area, in [0, 1)
    f32 mRandomRadius = 0;
    // 0xcc: random height offset of the rain area, in [-5, 5)
    f32 mRandomHeight = 0;
    // 0xd0: set once reflectChildArrows has initialised the launch countdowns
    bool mIsReflectStarted = false;
    // 0xd1: set when a child arrow reports that it hit the target
    bool mIsChildArrowHit = false;
    // 0xd2: set once the ToTargetTime countdown has ended
    bool mIsToTargetTimeEnded = false;
    // 0xd4: not read by any of the methods decompiled so far
    s32 _d4 = 0;
    // 0xd8: index of the child device that was selected last
    s32 mChildDeviceIdx = 0;
    // 0xdc: rotation of the rain area
    sead::Matrix33f mRotationMtx;
    // 0x100: countdowns until the arrow of each slot is launched
    s32 mArrowLaunchTimers[cNumRainArrows]{};
    // 0x114: position the rain area is calculated from
    sead::Vector3f mBasePos;
    // 0x120: position the rain area had when the "Open" state ended
    sead::Vector3f mOpenPos;
    // 0x12c: reflect messages, one per arrow rain child
    ChildArrowShotInfo mShotInfos[SiteBossChildActors::cNumArrowRainChildren];
    // 0x4ec: counts down while the "Open" state plays its animation
    ksys::Timer mOpenTimer;
    // 0x4f8: counts down until the reflected arrows may finish the action
    ksys::Timer mToTargetTimer;
    // 0x504: state of every arrow rain child
    ChildArrowState mChildArrowStates[SiteBossChildActors::cNumArrowRainChildren]{};
};
KSYS_CHECK_SIZE_NX150(BowChildArrowRain, 0x538);

}  // namespace uking::action
