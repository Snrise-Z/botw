#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class PlayerBarrierBlow : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PlayerBarrierBlow, ksys::act::ai::Ai)
public:
    explicit PlayerBarrierBlow(const InitArg& arg);
    ~PlayerBarrierBlow() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const float* mBlowRagdollTime_s{};

    /// Counts down while the ragdoll child is active.
    ksys::Timer mTimer{0.0f, 0.0f, -1.0f};  // 0x40
};
KSYS_CHECK_SIZE_NX150(PlayerBarrierBlow, 0x50);

}  // namespace uking::ai
