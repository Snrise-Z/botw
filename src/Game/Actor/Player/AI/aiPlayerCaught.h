#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PlayerCaught : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PlayerCaught, ksys::act::ai::Ai)
public:
    explicit PlayerCaught(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

    bool isFinished() const override;
    bool isChangeable() const override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(PlayerCaught, 0x38);

}  // namespace uking::ai
