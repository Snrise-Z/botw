#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraRevolve : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraRevolve, CameraAction)
public:
    explicit CameraRevolve(const InitArg& arg);
    ~CameraRevolve() override;

protected:
    void enterImpl_(ksys::act::ai::InlineParamPack* params) override;
    void calcImpl_() override;
    void leaveImpl_() override;
    void loadParamsImpl_() override;

private:
    f32 mTargetLongitude = 0.0f;
    f32 mLongitudeOffset = 0.0f;
    f32 mLongitudeCushion = 0.0f;
    f32 mStartRate = 0.0f;
    f32 mStartPhase = 0.0f;
    f32 mStartPhaseStep = 0.0f;
    f32 mRadius = 0.0f;
    f32 mAtHorizontalCushion = 0.0f;
    const f32* mLatTarget_s{};
    const f32* mLatCus_s{};
    const bool* mIsKeepLat_s{};
    const f32* mLngTarget_s{};
    const f32* mLngCus_s{};
    const bool* mIsKeepLng_s{};
    const f32* mRadiusMin_s{};
    const f32* mRadiusMax_s{};
    const f32* mRadiusCus_s{};
    const f32* mSideOffset_s{};
    const f32* mSideOffsetCus_s{};
    const sead::Vector3f* mWorldBaseOffset_s{};
    const sead::Vector3f* mPlayerBaseOffset_s{};
    const f32* mAtHCus_s{};
    const f32* mAtHCusSword_s{};
    const f32* mAtVCus_s{};
    const f32* mFovy_s{};
    const f32* mFovyCus_s{};
    const f32* mStartCus_s{};
};
KSYS_CHECK_SIZE_NX150(CameraRevolve, 0x108);

inline CameraRevolve::~CameraRevolve() = default;

}  // namespace uking::action
