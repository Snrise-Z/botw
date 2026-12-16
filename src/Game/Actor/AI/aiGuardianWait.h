#pragma once

#include "Game/Actor/AI/aiGuardianAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GuardianWait : public GuardianAI {
    SEAD_RTTI_OVERRIDE(GuardianWait, GuardianAI)
public:
    explicit GuardianWait(const InitArg& arg);
    ~GuardianWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(GuardianWait, 0x38);

}  // namespace uking::ai
