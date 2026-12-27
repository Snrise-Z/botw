#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/actSineEaseTimer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraFinder : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraFinder, CameraAction)
public:
    explicit CameraFinder(const InitArg& arg);
    ~CameraFinder() override;

protected:
    void enterImpl_(ksys::act::ai::InlineParamPack* params) override;
    void calcImpl_() override;
    void loadParamsImpl_() override;

private:
    f32 mLatitude = 0.0f;
    f32 mLatitudeOffset = 0.0f;
    f32 mPendingGyroLat = 0.0f;
    f32 mPendingGyroLng = 0.0f;
    f32 mRadiusOffset = 0.0f;
    sead::Vector3f mTargetAt;
    sead::Vector3f mAtOffset;
    f32 mFovy = 0.0f;
    f32 mFovyOffset = 0.0f;
    f32 mZoomRate = 0.0f;
    act::SineEaseTimer mTimer;
    const f32* mLatMin_s{};
    const f32* mLatMax_s{};
    const f32* mLatOffset_s{};
    const f32* mRadius_s{};
    const f32* mOffsetY_s{};
    const f32* mOffsetZ_s{};
    const f32* mAtCus_s{};
    const f32* mFovyMin_s{};
    const f32* mFovyMax_s{};
    const f32* mFovyCus_s{};
    const f32* mGyroScaleWithFovyMin_s{};
    const f32* mGyroScaleWithFovyMax_s{};
    bool mZoomActive = false;
    bool mApplyLatOffset = false;
};
KSYS_CHECK_SIZE_NX150(CameraFinder, 0x110);

}  // namespace uking::action
