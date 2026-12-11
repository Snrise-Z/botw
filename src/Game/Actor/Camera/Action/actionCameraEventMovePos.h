#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventMovePosBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventMovePos : public CameraEventMovePosBase {
    SEAD_RTTI_OVERRIDE(CameraEventMovePos, CameraEventMovePosBase)
public:
    explicit CameraEventMovePos(const InitArg& arg);

protected:
    // static_param at offset 0x360
    const bool* mAccept1FrameDelay_s{};
};

}  // namespace uking::action
