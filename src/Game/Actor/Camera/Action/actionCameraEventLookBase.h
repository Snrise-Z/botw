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
    // 0x4c
    uking::act::CameraState mCameraState;
    // 0x84
    u8 mLookState[0x95];
    // 0x119
    u8 mLatMode;
    // 0x11a
    u8 mReviseMode;
};
KSYS_CHECK_SIZE_NX150(CameraEventLookBase, 0x120);

inline CameraEventLookBase::~CameraEventLookBase() = default;

}  // namespace uking::action
