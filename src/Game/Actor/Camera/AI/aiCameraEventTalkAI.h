#pragma once

#include "Game/Actor/Camera/AI/aiCameraEventTalk.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class CameraEventTalkAI : public CameraEventTalk {
    SEAD_RTTI_OVERRIDE(CameraEventTalkAI, CameraEventTalk)
public:
    explicit CameraEventTalkAI(const InitArg& arg);

protected:
    void loadEventParamsImpl_() override;
    f32 getHeightOffset() const override;
    bool isAutoMode() const override;
    bool isNoConnect() const override;
    void initCameraPose() override;

    // 0x68
    /// "HeightOffset" static parameter.
    const f32* mHeightOffset_s{};
    // 0x70
    /// "CameraReset" dynamic parameter: whether the talk camera should switch back to auto mode.
    bool* mCameraReset_d{};
    // 0x78
    /// "NoConnect" dynamic parameter.
    bool* mNoConnect_d{};
};

KSYS_CHECK_SIZE_NX150(CameraEventTalkAI, 0x80);

}  // namespace uking::ai
