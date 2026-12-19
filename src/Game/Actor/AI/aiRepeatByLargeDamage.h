#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// Root AI of actors that repeat their "吹っ飛び" (blown off) child whenever they receive a
/// special damage type.
class RepeatByLargeDamage : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RepeatByLargeDamage, ksys::act::ai::Ai)
public:
    explicit RepeatByLargeDamage(const InitArg& arg);
    ~RepeatByLargeDamage() override;

    bool isFailed() const override;
    bool isFinished() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Set by enter_ so that the first calc_ after entering only clears it; the damage check
    /// happens on the following frames.
    /* 0x38 */ bool mJustEntered{};
};

KSYS_CHECK_SIZE_NX150(RepeatByLargeDamage, 0x40);

}  // namespace uking::ai
