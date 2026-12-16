#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventAnimFlow.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventAnimFlowForMapTower : public CameraEventAnimFlow {
    SEAD_RTTI_OVERRIDE(CameraEventAnimFlowForMapTower, CameraEventAnimFlow)
public:
    explicit CameraEventAnimFlowForMapTower(const InitArg& arg);
    ~CameraEventAnimFlowForMapTower() override;

protected:
    void getSceneName(sead::BufferedSafeString* name) override;
};

}  // namespace uking::action
