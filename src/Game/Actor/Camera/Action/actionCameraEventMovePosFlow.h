#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventMovePosBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraEventMovePosFlow : public CameraEventMovePosBase {
    SEAD_RTTI_OVERRIDE(CameraEventMovePosFlow, CameraEventMovePosBase)
public:
    explicit CameraEventMovePosFlow(const InitArg& arg);

protected:
    void loadEventParamsImpl_() override;
    f32 getPatternFovy(const Pattern& pattern) const override;
    bool isAccept1FrameDelay() const override;

    // dynamic_param at offset 0x360
    bool* mAccept1FrameDelay_d{};
};

KSYS_CHECK_SIZE_NX150(CameraEventMovePosFlow, 0x368);

}  // namespace uking::action
