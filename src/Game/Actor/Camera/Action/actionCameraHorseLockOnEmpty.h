#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraHorseLockOnEmpty : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraHorseLockOnEmpty, CameraAction)
public:
    explicit CameraHorseLockOnEmpty(const InitArg& arg);
    ~CameraHorseLockOnEmpty() override;

protected:
    void enterImpl_(ksys::act::ai::InlineParamPack* params) override;
    void calcImpl_() override;
    void leaveImpl_() override;
    void loadParamsImpl_() override;

private:
    f32 mElapsed = 0.0f;
    f32 mLatControl = 0.0f;
    f32 mLngControl = 0.0f;
    f32 mStartRate = 0.0f;
    f32 mStartPhaseStep = 0.0f;
    f32 mStartPhase = 0.0f;
    const f32* mStartCushion{};
    const f32* mLatSlow_s{};
    const f32* mLatFast_s{};
    const f32* mLatControlRangeUp_s{};
    const f32* mLatControlRangeDown_s{};
    const f32* mLatCus_s{};
    const f32* mLngControlRange_s{};
    const f32* mLngCus_s{};
    const f32* mRadiusSlow_s{};
    const f32* mRadiusFast_s{};
    const f32* mRadiusCus_s{};
    const sead::Vector3f* mWorldBaseOffset_s{};
    const sead::Vector3f* mPlayerBaseOffset_s{};
    const f32* mAtHCus_s{};
    const f32* mAtVCus_s{};
    const f32* mFovySlow_s{};
    const f32* mFovyFast_s{};
    const f32* mFovyCus_s{};
    const f32* mStartCus_s{};
    const f32* mSpeedMin_s{};
    const f32* mSpeedMax_s{};
};
KSYS_CHECK_SIZE_NX150(CameraHorseLockOnEmpty, 0x110);

}  // namespace uking::action
