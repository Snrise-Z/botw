#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class BeeSwarmReaction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BeeSwarmReaction, ksys::act::ai::Ai)
public:
    explicit BeeSwarmReaction(const InitArg& arg);
    ~BeeSwarmReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

private:
    bool hasChemicalContact();
    void changeToDamageReactionChild();
    inline bool isDamaged();
    inline void disableCollisionAndAttention();

    bool mJustEntered{};
};
KSYS_CHECK_SIZE_NX150(BeeSwarmReaction, 0x40);

}  // namespace uking::ai
