#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class LizalfosBreathAttack : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LizalfosBreathAttack, ksys::act::ai::Ai)
public:
    explicit LizalfosBreathAttack(const InitArg& arg);
    ~LizalfosBreathAttack() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Switches to the "疲れる" (tired) child. The action times given to it scale with how long
    /// the breath attack has been running past its minimum attack time.
    void changeToTireChild();

    // static_param at offset 0x38
    const int* mMinAttackTimeForTired_s{};
    // static_param at offset 0x40
    const int* mMinTiredTime_s{};
    // static_param at offset 0x48
    const float* mTiredTimeRate_s{};
    // 0x50
    ksys::Timer mTimer{0.0f, 0.0f, 1.0f};
};
KSYS_CHECK_SIZE_NX150(LizalfosBreathAttack, 0x60);

}  // namespace uking::ai
