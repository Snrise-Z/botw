#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

/// Runs the rune-specific setup for PowerupRune::oneShot_.
/// The body (0x7100ede640) has not been decompiled yet; only its signature is known.
void powerupRuneStuff(bool value);

class PowerupRune : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(PowerupRune, ksys::act::ai::Action)
public:
    explicit PowerupRune(const InitArg& arg);
    ~PowerupRune() override;

    bool init_(sead::Heap* heap) override;
    bool oneShot_() override;
    void loadParams_() override;

protected:
    // dynamic_param at offset 0x20
    int* mRuneType_d{};
};

}  // namespace uking::action
