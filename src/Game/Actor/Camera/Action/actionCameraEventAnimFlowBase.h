#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventAnimBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventAnimFlowBase : public CameraEventAnimBase {
    SEAD_RTTI_OVERRIDE(CameraEventAnimFlowBase, CameraEventAnimBase)
public:
    explicit CameraEventAnimFlowBase(const InitArg& arg);
    ~CameraEventAnimFlowBase() override = default;

protected:
    void resetElapsedTime() override;
    void updateElapsedTime() override;
    f32 getElapsedTime() const override;

    // 0x17c
    f32 mElapsedTime = 0.0f;
};

}  // namespace uking::action
