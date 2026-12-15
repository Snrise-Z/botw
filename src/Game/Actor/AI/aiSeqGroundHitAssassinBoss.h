#pragma once

#include "Game/Actor/AI/aiSeqGroundHit.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SeqGroundHitAssassinBoss : public SeqGroundHit {
    SEAD_RTTI_OVERRIDE(SeqGroundHitAssassinBoss, SeqGroundHit)
public:
    explicit SeqGroundHitAssassinBoss(const InitArg& arg);
    ~SeqGroundHitAssassinBoss() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // 0x50
    s32 mCounter = 0;
};
KSYS_CHECK_SIZE_NX150(SeqGroundHitAssassinBoss, 0x58);

}  // namespace uking::ai
