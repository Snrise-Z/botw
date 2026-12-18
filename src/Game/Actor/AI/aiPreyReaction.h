#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PreyReaction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PreyReaction, ksys::act::ai::Ai)
public:
    explicit PreyReaction(const InitArg& arg);
    ~PreyReaction() override;

    bool isFinished() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    /// Picks the damage reaction child for the actor's current damage. Falls back to the
    /// generic damage reaction when the damage matches no specific branch.
    virtual void startReactionMaybe();
    /// Picks the reaction child that corresponds to the actor's current damage and element
    /// states. Returns whether a child was selected.
    virtual bool changeToDamageReaction();

protected:
    /// Set by enter_ so that the first calc_ after entering only clears it; reaction selection
    /// happens on the following frames.
    /* 0x38 */ bool mJustEntered{};
};
KSYS_CHECK_SIZE_NX150(PreyReaction, 0x40);

}  // namespace uking::ai
