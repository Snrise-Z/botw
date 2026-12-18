#pragma once

#include "Game/Actor/Camera/AI/aiCameraEventTalk.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class CameraEventTalkAIRet : public CameraEventTalk {
    SEAD_RTTI_OVERRIDE(CameraEventTalkAIRet, CameraEventTalk)
public:
    explicit CameraEventTalkAIRet(const InitArg& arg);

protected:
    void loadEventParamsImpl_() override;
    f32 getHeightOffset() const override;
    f32 getCount() const override;
    void initSavePoint() override;
    void initCameraPose() override;
    void addManualParamsMaybe(ksys::act::ai::InlineParamPack* params) override;

    // static_param at offset 0x68
    const f32* mHeightOffset_s{};
    // dynamic_param at offset 0x70
    s32* mSavePoint_d{};
    // dynamic_param at offset 0x78
    f32* mCount_d{};
    // 0x80
    /// Save point index the talk camera returns to, resolved from the "SavePoint" parameter.
    s32 mSavePointIdx{};
};
KSYS_CHECK_SIZE_NX150(CameraEventTalkAIRet, 0x88);

}  // namespace uking::ai
