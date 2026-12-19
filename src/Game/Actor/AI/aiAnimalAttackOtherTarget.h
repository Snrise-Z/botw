#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AnimalAttackOtherTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AnimalAttackOtherTarget, ksys::act::ai::Ai)
public:
    explicit AnimalAttackOtherTarget(const InitArg& arg);
    ~AnimalAttackOtherTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Set once the actor has recorded attack information, so that the action switches to the
    /// post-attack child instead of waiting again.
    /* 0x38 */ bool mHasAttackInfo = false;
};
KSYS_CHECK_SIZE_NX150(AnimalAttackOtherTarget, 0x40);

}  // namespace uking::ai
