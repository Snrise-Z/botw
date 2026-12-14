#pragma once

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Camera/Action/actionCameraEventLookBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraEventLook : public CameraEventLookBase {
    SEAD_RTTI_OVERRIDE(CameraEventLook, CameraEventLookBase)
public:
    explicit CameraEventLook(const InitArg& arg);
    ~CameraEventLook() override;

protected:
    void loadEventParamsImpl_() override;
    void initLookTarget() override;
    void getLookTargetMtx(sead::Matrix34f* mtx) override;

private:
    // 0x120
    ksys::act::BaseProcLink mProcLink;
    // 0x130
    sead::SafeString mTargetUniqueName_d;
    // 0x140
    s32 mTargetIndex = 0;
};
KSYS_CHECK_SIZE_NX150(CameraEventLook, 0x148);

}  // namespace uking::action
