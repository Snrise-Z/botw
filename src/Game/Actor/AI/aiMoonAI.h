#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class MoonAI : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(MoonAI, ksys::act::ai::Ai)
public:
    explicit MoonAI(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(MoonAI, 0x38);

}  // namespace uking::ai
