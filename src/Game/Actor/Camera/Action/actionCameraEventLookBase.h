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
    ~CameraEventLookBase() override = default;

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
    u8 _84[0x95];
    // 0x119
    u8 _119;
    u8 _11a;
};
KSYS_CHECK_SIZE_NX150(CameraEventLookBase, 0x120);

}  // namespace uking::action
