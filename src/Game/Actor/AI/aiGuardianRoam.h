#pragma once

#include "Game/Actor/AI/aiGuardianAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GuardianRoam : public GuardianAI {
    SEAD_RTTI_OVERRIDE(GuardianRoam, GuardianAI)
public:
    explicit GuardianRoam(const InitArg& arg);
    ~GuardianRoam() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const int* mMoveTime_s{};
    // static_param at offset 0x40
    const float* mMoveRadius_s{};
    /* 0x48 */ f32 mMoveAngle{};
    /* 0x4c */ f32 mMoveTimer{};
};
KSYS_CHECK_SIZE_NX150(GuardianRoam, 0x50);

}  // namespace uking::ai
