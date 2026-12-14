#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LastAttackerSpecialActionSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LastAttackerSpecialActionSelect, ksys::act::ai::Ai)
public:
    explicit LastAttackerSpecialActionSelect(const InitArg& arg);
    ~LastAttackerSpecialActionSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    // static_param at offset 0x38
    const bool* mIsAngerActorSpecial_s{};
};
KSYS_CHECK_SIZE_NX150(LastAttackerSpecialActionSelect, 0x40);

}  // namespace uking::ai
