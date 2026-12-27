#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraAbyss : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraAbyss, CameraAction)
public:
    explicit CameraAbyss(const InitArg& arg);

protected:
    void enterImpl_(ksys::act::ai::InlineParamPack* params) override;
    void calcImpl_() override;
    void loadParamsImpl_() override;

private:
    sead::Vector3f mNearPlaneTarget = sead::Vector3f::zero;
    f32 mHorizontalRadius = 0.0f;
    const f32* mRadiusMin_s{};
    const f32* mFovy_s{};
    f32 mRadiusMin = 0.0f;
    f32 mFovy = 0.0f;
};
KSYS_CHECK_SIZE_NX150(CameraAbyss, 0x78);

}  // namespace uking::action
