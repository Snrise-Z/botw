#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RemainsFireBattleStepSelector : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RemainsFireBattleStepSelector, ksys::act::ai::Ai)
public:
    explicit RemainsFireBattleStepSelector(const InitArg& arg);
    ~RemainsFireBattleStepSelector() override;

    bool isFailed() const override;
    bool isFinished() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    bool reenter_(ksys::act::ai::ActionBase* other, bool x) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// How many of the three attacks have been performed so far.
    /// 0 = "1st", 1 = "2nd", 2 = "3rd", 3 = "Idle".
    /* 0x38 */ s32 mNumAttacksDone{};
    /* 0x3c */ s32 mPrevNumAttacksDone{};
};

KSYS_CHECK_SIZE_NX150(RemainsFireBattleStepSelector, 0x40);

}  // namespace uking::ai
