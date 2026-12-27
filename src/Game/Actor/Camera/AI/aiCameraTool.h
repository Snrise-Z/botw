#pragma once

#include "Game/Actor/Camera/AI/aiCameraAI.h"
#include "Game/Actor/Camera/actCameraPackRequestArg.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CameraTool : public CameraAI {
    SEAD_RTTI_OVERRIDE(CameraTool, CameraAI)
public:
    explicit CameraTool(const InitArg& arg);
    ~CameraTool() override;

protected:
    bool initImpl_(sead::Heap* heap) override;
    void enterImpl_(ksys::act::ai::InlineParamPack* params) override;
    void calcImpl_() override;

private:
    act::CameraPackRequestArg mPreviousRequest;
    u32 mPreviousMode = 0;
};
KSYS_CHECK_SIZE_NX150(CameraTool, 0xc0);

}  // namespace uking::ai
