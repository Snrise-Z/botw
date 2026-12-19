#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PlayerCamera : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PlayerCamera, ksys::act::ai::Ai)
public:
    explicit PlayerCamera(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

    bool isFinished() const override;
    bool isChangeable() const override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(PlayerCamera, 0x38);

}  // namespace uking::ai
