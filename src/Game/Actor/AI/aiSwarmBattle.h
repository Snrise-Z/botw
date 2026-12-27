#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SwarmBattle : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SwarmBattle, ksys::act::ai::Ai)
public:
    explicit SwarmBattle(const InitArg& arg);
    ~SwarmBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool isFailed() const override;

private:
    inline void resetAttackInterval();
    inline void changeToBattleChild(const char* name);
    void changeToRapidAscendChild();
    void changeToAscendFailedChild();
    bool canStartAttackOnTarget();

    // static_param at offset 0x38
    const float* mFailedRiseHeight_s{};
    // static_param at offset 0x40
    const float* mRiseFailedMoveDist_s{};
    // static_param at offset 0x48
    const float* mAttackIntervalIntensity_s{};

    s32 mConsecutiveAttackFailures{};
};
KSYS_CHECK_SIZE_NX150(SwarmBattle, 0x58);

}  // namespace uking::ai
