#pragma once

#include "Game/Actor/Camera/AI/aiCameraEvent.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CameraEventReturnSavePoint : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventReturnSavePoint, CameraEvent)
public:
    explicit CameraEventReturnSavePoint(const InitArg& arg);

protected:
    void enterEventImpl_(ksys::act::ai::InlineParamPack* params) override;
    void calcEventImpl_() override;
    void loadEventParamsImpl_() override;

    // 0x48
    const int* mSavePoint_s{};
    // 0x50
    s32* mReviseMode_d{};
    // 0x58
    f32* mCount_d{};
    // 0x60
    bool* mCollisionInterpolateSkip_d{};
    // 0x68
    s32 mSavePoint{};
};

KSYS_CHECK_SIZE_NX150(CameraEventReturnSavePoint, 0x70);

}  // namespace uking::ai
