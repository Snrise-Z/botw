#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraMotorcycleLockOnEmpty : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraMotorcycleLockOnEmpty, CameraAction)
public:
    explicit CameraMotorcycleLockOnEmpty(const InitArg& arg);
    ~CameraMotorcycleLockOnEmpty() override;

protected:
    void enterImpl_(ksys::act::ai::InlineParamPack* params) override;
    void calcImpl_() override;
    void leaveImpl_() override;
    void loadParamsImpl_() override;

private:
    void updateSpeedRate();

    const f32* mSpeedMax_s{};
    const f32* mSpeedMin_s{};
    const f32* mLatitudeMin_s{};
    const f32* mLatitudeMax_s{};
    const f32* mAutoLatitudeSlow_s{};
    const f32* mAutoLatitudeFast_s{};
    const f32* mAutoLatitudeB2ICushion_s{};
    const f32* mAutoLngBaseCushion_s{};
    const f32* mAutoLngMaxRotSpeed_s{};
    const f32* mCameraRadiusSlow_s{};
    const f32* mCameraRadiusFast_s{};
    const f32* mCameraRadiusB2ICushion_s{};
    const f32* mCameraFollowRotCushion_s{};
    const f32* mCameraFollowPosCushionX_s{};
    const f32* mCameraFollowPosCushionYUp_s{};
    const f32* mCameraFollowPosCushionYDown_s{};
    const f32* mCameraFollowPosCushionZ_s{};
    const f32* mFovySlow_s{};
    const f32* mFovyFast_s{};
    const f32* mFovyBaseCushion_s{};
    const f32* mSwitchingCushionRate_s{};
    const sead::Vector3f* mAtOffsetWorld_s{};
    const sead::Vector3f* mAtOffsetLocal_s{};
    f32 mSpeedRate = 0.0f;
    f32 mTargetLongitude;
    f32 mTargetLatitude;
    f32 mTargetRadius = 0.0f;
    sead::Vector3f mTargetAt = sead::Vector3f::zero;
    f32 mTargetFovy = 0.0f;
    f32 mLongitude;
    f32 mLatitude;
    f32 mRadius = 0.0f;
    sead::Vector3f mAt = sead::Vector3f::zero;
    f32 mFovy = 0.0f;
    f32 mLongitudeOffset;
    f32 mLatitudeOffset;
    f32 mRadiusOffset = 0.0f;
    sead::Vector3f mAtOffset = sead::Vector3f::zero;
    f32 mFovyOffset = 0.0f;
    f32 mSwitchingRate = 0.0f;
    bool mResetOnNextCalc = false;
    sead::Matrix34f mMotorcycleMtx = sead::Matrix34f::ident;
    f32 mRotationFollowWeight = 0.0f;
};
KSYS_CHECK_SIZE_NX150(CameraMotorcycleLockOnEmpty, 0x1a0);

inline CameraMotorcycleLockOnEmpty::~CameraMotorcycleLockOnEmpty() = default;

}  // namespace uking::action
