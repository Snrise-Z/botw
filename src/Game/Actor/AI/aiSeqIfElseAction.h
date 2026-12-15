#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SeqIfElseAction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SeqIfElseAction, ksys::act::ai::Ai)
public:
    explicit SeqIfElseAction(const InitArg& arg);
    ~SeqIfElseAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    bool isFinished() const override;
    bool isFailed() const override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const int* mFailType_s{};
};
KSYS_CHECK_SIZE_NX150(SeqIfElseAction, 0x40);

}  // namespace uking::ai
