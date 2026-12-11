#pragma once

#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraEventMovePosBase : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventMovePosBase, CameraEvent)
public:
    explicit CameraEventMovePosBase(const InitArg& arg);
    ~CameraEventMovePosBase() override;

protected:
    // FIXME: model the actual members (CameraState x5, BaseProcLink, matrices, ...)
    u8 _x_0x48[0x318];
};
KSYS_CHECK_SIZE_NX150(CameraEventMovePosBase, 0x360);

}  // namespace uking::action
