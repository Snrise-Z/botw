#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// Root AI of the camera edit camera. It switches to the child AI that matches the camera pack
/// the camera is currently using.
class CameraEditRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(CameraEditRoot, ksys::act::ai::Ai)
public:
    explicit CameraEditRoot(const InitArg& arg);

    bool init_(sead::Heap* heap) override;

protected:
    void calc_() override;
};

}  // namespace uking::ai
