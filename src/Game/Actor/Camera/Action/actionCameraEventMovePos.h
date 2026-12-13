#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventMovePosBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraEventMovePos : public CameraEventMovePosBase {
    SEAD_RTTI_OVERRIDE(CameraEventMovePos, CameraEventMovePosBase)
public:
    explicit CameraEventMovePos(const InitArg& arg);

protected:
    void loadEventParamsImpl_() override;
    f32 getPatternFovy(const Pattern& pattern) const override;
    bool isAccept1FrameDelay() const override;

    // static_param at offset 0x360
    const bool* mAccept1FrameDelay_s{};
};

KSYS_CHECK_SIZE_NX150(CameraEventMovePos, 0x368);

}  // namespace uking::action
