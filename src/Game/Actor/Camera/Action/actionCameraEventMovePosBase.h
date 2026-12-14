#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCameraState.h"
#include "Game/Actor/actSineEaseTimer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraEventMovePosBase : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventMovePosBase, CameraEvent)
public:
    explicit CameraEventMovePosBase(const InitArg& arg);
    ~CameraEventMovePosBase() override = default;

protected:
    // The static parameters of one "Pattern<n>" (AtX, AtY, ... Fovy, Use).
    struct Pattern {
        // 0x00
        const f32* mAtX_s{};
        // 0x08
        const f32* mAtY_s{};
        // 0x10
        const f32* mAtZ_s{};
        // 0x18
        const f32* mPosX_s{};
        // 0x20
        const f32* mPosY_s{};
        // 0x28
        const f32* mPosZ_s{};
        // 0x30
        const f32* mFovy_s{};
        // 0x38
        const bool* mUse_s{};
    };

    void loadEventParamsImpl_() override;
    virtual f32 getPatternFovy(const Pattern& pattern) const;
    virtual bool isAccept1FrameDelay() const;

    // Camera state captured when the event starts, used as the interpolation source.
    // 0x4c
    uking::act::CameraState mStartCameraState;
    // Base state derived from mStartCameraState, used to compute the target.
    // 0x84
    uking::act::CameraState mBaseCameraState;
    // Target camera state built from the Pattern parameters.
    // 0xbc
    uking::act::CameraState mPatternCameraState;
    // Target camera state once the At/Pos append modes have been applied; the interpolation
    // destination.
    // 0xf4
    uking::act::CameraState mTargetCameraState;
    // Snapshot of the camera that is currently in use.
    // 0x12c
    uking::act::CameraState mCurrentCameraState;
    // 0x164
    s16 mTargetActor1Idx{-1};
    // 0x166
    s16 mTargetActor2Idx{-1};
    // 0x168
    ksys::act::BaseProcLink mTargetActor1Link;
    // 0x178
    ksys::act::BaseProcLink mTargetActor2Link;
    // 0x188
    sead::Matrix34f mTargetActor1Mtx;
    // 0x1b8
    sead::Matrix34f mTargetActor2Mtx;
    // 0x1e8
    sead::Vector3f mTargetActor1LookAtPos;
    // 0x1f4
    sead::Vector3f mTargetActor2LookAtPos;
    // 0x200
    f32 mElapsedTime{};
    // 0x204 (alignment)
    u32 _204{};
    // 0x208
    uking::act::SineEaseTimer mEaseTimer;
    // 0x228
    f32 mCushionCurrent{};
    // 0x22c
    f32 mCushion{};
    // pattern static params at offset 0x230
    Pattern mPattern;
    // static_param at offset 0x270
    const s32* mTargetActor1_s{};
    // static_param at offset 0x278
    const s32* mTargetActor2_s{};
    // static_param at offset 0x280
    const s32* mAtAppendMode_s{};
    // static_param at offset 0x288
    const s32* mPosAppendMode_s{};
    // static_param at offset 0x290
    const s32* mFovyAppendMode_s{};
    // static_param at offset 0x298
    const s32* mMotionMode_s{};
    // static_param at offset 0x2a0
    const s32* mBaseMode_s{};
    // dynamic_param at offset 0x2a8
    s32* mReviseModeEnd_d{};
    // dynamic_param at offset 0x2b0
    f32* mLatShiftRange_d{};
    // dynamic_param at offset 0x2b8
    f32* mLngShiftRange_d{};
    // dynamic_param at offset 0x2c0
    s32* mActorIgnoringCollision_d{};
    // dynamic_param at offset 0x2c8
    f32* mCount_d{};
    // dynamic_param at offset 0x2d0
    f32* mCushion_d{};
    // dynamic_param at offset 0x2d8
    bool* mStartCalcOnly_d{};
    // dynamic_param at offset 0x2e0
    bool* mCollisionInterpolateSkip_d{};
    // static_param at offset 0x2e8
    sead::SafeString mActorName1_s;
    // static_param at offset 0x2f8
    sead::SafeString mActorName2_s;
    // static_param at offset 0x308
    sead::SafeString mUniqueName1_s;
    // static_param at offset 0x318
    sead::SafeString mUniqueName2_s;
    // static_param at offset 0x328
    sead::SafeString mGameDataVec3fCameraPos_s;
    // static_param at offset 0x338
    sead::SafeString mGameDataVec3fCameraAt_s;
    // 0x348
    f32 mLatShiftRange{};
    // 0x34c
    f32 mLngShiftRange{};
    // 0x350
    s32 mActorIgnoringCollision{};
    // 0x354
    s16 mTargetActorWaitFrames{};
    // 0x356
    u8 mFlags{};
    // 0x357
    u8 mTargetActor1LinkState{};
    // 0x358
    u8 mTargetActor2LinkState{};
    // 0x359
    u8 mAtAppendMode{};
    // 0x35a
    u8 mPosAppendMode{};
    // 0x35b
    u8 mFovyAppendMode{};
    // 0x35c
    u8 mBaseMode{};
    // 0x35d
    u8 mMotionMode{};
    // 0x35e
    u8 _35e{};
    // 0x35f
    u8 mReviseMode{};
};

KSYS_CHECK_SIZE_NX150(CameraEventMovePosBase, 0x360);

}  // namespace uking::action
