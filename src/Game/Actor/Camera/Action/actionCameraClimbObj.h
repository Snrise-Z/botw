#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/actSineEaseTimer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraClimbObj : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraClimbObj, CameraAction)
public:
    explicit CameraClimbObj(const InitArg& arg);
    ~CameraClimbObj() override;

protected:
    bool initImpl_(sead::Heap* heap) override;
    void enterImpl_(ksys::act::ai::InlineParamPack* params) override;
    void calcImpl_() override;
    void leaveImpl_() override;
    void loadParamsImpl_() override;

private:
    sead::Vector3f mTargetAt = sead::Vector3f::zero;
    sead::Vector3f mAtOffset = sead::Vector3f::zero;
    f32 mMaxAtOffset = 0.0f;
    sead::Vector3f mGoalAt = sead::Vector3f::zero;
    sead::Vector3f mClimbPos = sead::Vector3f::zero;
    f32 mHeightOffset = 0.0f;
    f32 mLatitude;
    f32 mLatitudeOffset;
    f32 mLongitude;
    f32 mLongitudeOffset;
    f32 mRadius = 0.0f;
    f32 mRadiusOffset = 0.0f;
    f32 mFovy = 0.0f;
    f32 mFovyOffset = 0.0f;
    act::SineEaseTimer mTimer;
    f32 mTargetLongitude;
    const f32* mLat_s{};
    const f32* mLatMin_s{};
    const f32* mLatMax_s{};
    const f32* mLatStickScale_s{};
    const f32* mLngStickScale_s{};
    const f32* mRadius_s{};
    const f32* mOffsetY_s{};
    const f32* mFovy_s{};
    f32 mTargetLatitude = 0.0f;
    f32 mLatMin = 0.0f;
    f32 mLatMax = 0.0f;
    f32 mTargetRadius = 0.0f;
    f32 mTargetFovy = 0.0f;
    u8 mLongitudeFlags{};
    u8 mConnectMode = 3;
};
KSYS_CHECK_SIZE_NX150(CameraClimbObj, 0x128);

}  // namespace uking::action
