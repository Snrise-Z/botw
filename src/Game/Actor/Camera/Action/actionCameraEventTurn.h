#pragma once

#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCameraState.h"
#include "Game/Actor/actSineEaseTimer.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventTurn : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventTurn, CameraEvent)
public:
    explicit CameraEventTurn(const InitArg& arg);
    ~CameraEventTurn() override;

protected:
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void loadEventParamsImpl_() override;

private:
    act::CameraState mInitialState;
    f32 mElapsed = 0.0f;
    act::SineEaseTimer mTimer;
    s32* mReviseModeRunning_d{};
    f32* mPosX_d{};
    f32* mPosY_d{};
    f32* mPosZ_d{};
    f32* mCount_d{};
    f32* mCushion_d{};
    u8 mReviseMode = 1;
};
KSYS_CHECK_SIZE_NX150(CameraEventTurn, 0xe0);

}  // namespace uking::action
