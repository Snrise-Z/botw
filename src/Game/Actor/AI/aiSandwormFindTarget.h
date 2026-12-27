#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class SandwormFindTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SandwormFindTarget, ksys::act::ai::Ai)
public:
    explicit SandwormFindTarget(const InitArg& arg);
    ~SandwormFindTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mLostTimer_s{};
    // static_param at offset 0x40
    const float* mLostVMin_s{};
    // static_param at offset 0x48
    const float* mLostVMax_s{};
    // static_param at offset 0x50
    const float* mLostRange_s{};
    // static_param at offset 0x58
    const float* mAttackRange_s{};

private:
    bool isBeyondAttackRange(ksys::act::Actor* actor) const;
    bool isTargetLost(ksys::act::Actor* actor) const;
    void changeToMove();
    void changeToThreaten();
    void changeToBattle();

    /* 0x60 */ f32 mLostTimer{};
    /* 0x64 */ s32 mLostTimerMin{};
    /* 0x68 */ s32 mLostTimerMax{};
};
KSYS_CHECK_SIZE_NX150(SandwormFindTarget, 0x70);

}  // namespace uking::ai
