#pragma once

#include "Game/Actor/Damage/actAllNoDamageDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class InvincibleHiddenOctarock : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(InvincibleHiddenOctarock, ksys::act::ai::Ai)
public:
    explicit InvincibleHiddenOctarock(const InitArg& arg);
    ~InvincibleHiddenOctarock() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

protected:
    // 0x38
    uking::act::AllNoDamageDamageCallback mDamageCallback;
};

}  // namespace uking::ai
