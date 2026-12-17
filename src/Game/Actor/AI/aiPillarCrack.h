#pragma once

#include "Game/Actor/Damage/actPillarCrackDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PillarCrack : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PillarCrack, ksys::act::ai::Ai)
public:
    explicit PillarCrack(const InitArg& arg);
    ~PillarCrack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // 0x38
    uking::act::PillarCrackDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(PillarCrack, 0x70);

}  // namespace uking::ai
