#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SwarmReaction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SwarmReaction, ksys::act::ai::Ai)
public:
    explicit SwarmReaction(const InitArg& arg);
    ~SwarmReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    virtual bool isDamaged();
    virtual void changeToDamageReaction();
    virtual void changeToDeath();

    /// The initial damage has already been handled by enter_.
    /* 0x38 */ bool mJustEntered = false;
};
KSYS_CHECK_SIZE_NX150(SwarmReaction, 0x40);

}  // namespace uking::ai
