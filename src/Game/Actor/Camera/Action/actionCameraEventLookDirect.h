#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventLookBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventLookDirect : public CameraEventLookBase {
    SEAD_RTTI_OVERRIDE(CameraEventLookDirect, CameraEventLookBase)
public:
    explicit CameraEventLookDirect(const InitArg& arg);
    // NON_MATCHING: codegen only. CameraEventLookBase's destructor is defined out of line, so this
    // build emits a call to it instead of inlining it as the original does; the destruction order
    // is identical.
    ~CameraEventLookDirect() override = default;

protected:
};

}  // namespace uking::action
