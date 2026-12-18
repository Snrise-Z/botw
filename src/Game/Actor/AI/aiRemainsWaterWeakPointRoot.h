#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// Notifies the actors linked to the remains' placement object (and the player) that the water
/// relic's weak point was attacked.
/// The body (0x710054c520) has not been decompiled yet; only its signature is known.
void notifyLinkedRemainsWater(ksys::act::ai::ActionBase* action);

class RemainsWaterWeakPointRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RemainsWaterWeakPointRoot, ksys::act::ai::Ai)
public:
    explicit RemainsWaterWeakPointRoot(const InitArg& arg);
    ~RemainsWaterWeakPointRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Returns whether the actor was hit by an electric arrow while its counter-attack window
    /// was open.
    bool isAttackedByElectricArrow();
};

KSYS_CHECK_SIZE_NX150(RemainsWaterWeakPointRoot, 0x38);

}  // namespace uking::ai
