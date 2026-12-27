#pragma once

#include <math/seadMatrix.h>

#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCameraState.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraEventLookBase : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventLookBase, CameraEvent)
public:
    explicit CameraEventLookBase(const InitArg& arg);
    ~CameraEventLookBase() override;

protected:
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void loadEventParamsImpl_() override;

    virtual void initLookTarget();
    virtual void getLookTargetMtx(sead::Matrix34f* mtx);

private:
    void calcGoalLatFromTargetMtx();

    // 0x4c
    uking::act::CameraState mCameraState;
    // 0x84
    u8 mLookState[0xc]{};
    f32 mLatMin{};
    f32 mLatMax{};
    f32 mGoalRadius{};
    f32 mGoalLat{};
    f32 mGoalLng{};
    f32 mGoalFovy{};
    f32* mAngle_d{};
    f32* mNear_d{};
    f32* mMiddle_d{};
    f32* mFar_d{};
    f32* mLatMin_d{};
    f32* mLatMax_d{};
    f32* mFovyMin_d{};
    f32* mFovyMax_d{};
    f32* mCount_d{};
    s32* mLatMode_d{};
    s32* mReviseMode_d{};
    bool* mBaseAngleCamera_d{};
    bool* mBack_d{};
    bool* mBgHitJump_d{};
    u8 mDistanceRange{};
    // 0x119
    u8 mLatMode = 2;
    // 0x11a
    u8 mReviseMode = 2;
};
KSYS_CHECK_SIZE_NX150(CameraEventLookBase, 0x120);

inline CameraEventLookBase::~CameraEventLookBase() = default;

}  // namespace uking::action
