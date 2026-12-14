#pragma once

#include "Game/Actor/AI/aiSeqTwoAction.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SeqPursuit : public SeqTwoAction {
    SEAD_RTTI_OVERRIDE(SeqPursuit, SeqTwoAction)
public:
    explicit SeqPursuit(const InitArg& arg);
    ~SeqPursuit() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool shouldFinish() const override;
    bool shouldChangeToSecondAction() const override;

    // static_param at offset 0x50
    const int* mPursuitPer_s{};
    // static_param at offset 0x58
    const int* mWeaponIdx_s{};
    // static_param at offset 0x60
    const float* mPursuitDist_s{};
    // static_param at offset 0x68
    const bool* mIsEndPursuit_s{};
    // static_param at offset 0x70
    const bool* mIsGuardNoPursuit_s{};
    /// Set while the current attack hit must not interrupt the pursuit.
    // 0x78
    bool mIsPursuitBlocked{};
    /// Whether the pursuit was picked for this cycle, based on the PursuitPer percentage.
    // 0x79
    bool mShouldPursue{};
};
KSYS_CHECK_SIZE_NX150(SeqPursuit, 0x80);

}  // namespace uking::ai
