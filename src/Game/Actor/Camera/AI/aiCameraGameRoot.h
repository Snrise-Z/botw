#pragma once

#include "Game/Actor/Camera/AI/aiCameraAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class CameraGameRoot : public CameraAI {
    SEAD_RTTI_OVERRIDE(CameraGameRoot, CameraAI)
public:
    explicit CameraGameRoot(const InitArg& arg);

protected:
    void calcImpl_() override;
};
KSYS_CHECK_SIZE_NX150(CameraGameRoot, 0x48);

}  // namespace uking::ai
