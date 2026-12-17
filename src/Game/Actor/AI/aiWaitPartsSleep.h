#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class WaitPartsSleep : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WaitPartsSleep, ksys::act::ai::Ai)
public:
    explicit WaitPartsSleep(const InitArg& arg);
    ~WaitPartsSleep() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
};
KSYS_CHECK_SIZE_NX150(WaitPartsSleep, 0x38);

}  // namespace uking::ai
