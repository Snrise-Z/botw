#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/actSineEaseTimer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraWaterfallClimb : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraWaterfallClimb, CameraAction)
public:
    explicit CameraWaterfallClimb(const InitArg& arg);
    ~CameraWaterfallClimb() override;

protected:
    void enterImpl_(ksys::act::ai::InlineParamPack* params) override;
    void calcImpl_() override;
    void loadParamsImpl_() override;

private:
    void updateClampedParamsAndHeightLimits();

    u32 mMode = 3;
    sead::Vector3f mTargetAt = sead::Vector3f::zero;
    sead::Vector3f mAtOffset = sead::Vector3f::zero;
    f32 mLongitude;
    f32 mLongitudeOffset;
    f32 mHeight = 0.0f;
    f32 mHeightOffset = 0.0f;
    f32 mHorizontalRadius = 0.0f;
    f32 mHorizontalRadiusOffset = 0.0f;
    f32 mFovyOffset = 0.0f;
    f32 mTargetHorizontalRadius = 0.0f;
    f32 mTargetHeight = 0.0f;
    f32 mManualHeightMin = 0.0f;
    f32 mManualHeightMax = 0.0f;
    f32 mTurnDirection = 0.0f;
    act::SineEaseTimer mTimer;
    const f32* mLat_s{};
    const f32* mLng_s{};
    const f32* mRadius_s{};
    const f32* mHeightAllowance_s{};
    const f32* mManualHeightMin_s{};
    const f32* mManualHeightMax_s{};
    const f32* mOffsetY_s{};
    const f32* mFovy_s{};
    f32 mLat = 0.0f;
    f32 mLng = 0.0f;
    f32 mRadius = 0.0f;
    f32 mHeightAllowance = 0.0f;
    f32 mFovy = 0.0f;
    u8 mConnectFlags{};
};
KSYS_CHECK_SIZE_NX150(CameraWaterfallClimb, 0x110);

}  // namespace uking::action
