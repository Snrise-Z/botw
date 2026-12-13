#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SeqTwoAction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SeqTwoAction, ksys::act::ai::Ai)
public:
    explicit SeqTwoAction(const InitArg& arg);

    bool isChangeable() const override;
    bool isFinished() const override;
    bool isFailed() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;
    void handlePendingChildChange_() override;

    /// Returns whether the sequence should finish.
    virtual bool shouldFinish() const;
    /// Returns whether the sequence should switch to the second action.
    virtual bool shouldChangeToSecondAction() const;
    /// Returns whether the first action should be skipped when entering.
    virtual bool shouldSkipFirstAction() const;

    // static_param at offset 0x38
    const bool* mIsFinishedByFailAction_s{};
    // static_param at offset 0x40
    const bool* mIsEndChangeable_s{};
    // static_param at offset 0x48
    const bool* mIsNoChangeable_s{};
};
KSYS_CHECK_SIZE_NX150(SeqTwoAction, 0x50);

}  // namespace uking::ai
