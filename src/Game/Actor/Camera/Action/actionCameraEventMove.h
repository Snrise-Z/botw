#pragma once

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

class CameraEventMove : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventMove, CameraEvent)
public:
    explicit CameraEventMove(const InitArg& arg);
    ~CameraEventMove() override;

protected:
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void leaveEventImpl_() override;
    void loadEventParamsImpl_() override;
    bool handleMessage_(const ksys::Message& message) override;

private:
    void applyInterpolatedCameraState();

    act::CameraState mInitialState;
    act::CameraState mTargetState;
    act::CameraState mPreviousState;
    ksys::act::BaseProcLink mTargetLink;
    ksys::act::BaseProcLink mOtherLink;
    sead::Matrix34f mTargetMtx;
    sead::Matrix34f mOtherMtx;
    sead::Vector3f mLookAtPos;
    sead::Matrix34f mFrontMtx;
    s32 mFrontAxis = 0;
    f32 mFrontSign = 1.0f;
    sead::Vector3f mInitialPolar;
    sead::Vector3f mAvoidancePolar;
    f32 mElapsed = 0.0f;
    act::SineEaseTimer mTimer;

    const s32* mTargetActor_s{};
    const s32* mFrontBoneAxis_s{};
    const s32* mReviseModeRunning_s{};
    const s32* mReviseModeEnd_s{};
    const f32* mRadius_s{};
    const f32* mFovy_s{};
    const bool* mFrontBoneAxisReverse_s{};
    const bool* mCollisionInterpolateSkip_s{};
    sead::SafeString mFrontBoneName_s;
    f32* mLat_d{};
    f32* mLng_d{};
    f32* mCount_d{};
    bool* mPlayerRelative_d{};
    bool* mStartCalcOnly_d{};
    bool* mUseImaginaryLineAngle_d{};
    bool* mCancelDrawOther_d{};
    bool* mLatReverse_d{};
    bool* mLngReverse_d{};
    bool* mNearSide_d{};
    sead::Vector3f* mOffset_d{};

    u8 mActorUpdateFlags{};
    u8 mCalculationFlags{};
    u8 mNearSide{};
    u8 mTargetActor = 2;
    u8 mReviseModeRunning = 1;
    u8 mReviseModeEnd = 1;
};
KSYS_CHECK_SIZE_NX150(CameraEventMove, 0x2a8);

}  // namespace uking::action
