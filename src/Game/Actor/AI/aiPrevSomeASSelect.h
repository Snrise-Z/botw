#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PrevSomeASSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PrevSomeASSelect, ksys::act::ai::Ai)
public:
    explicit PrevSomeASSelect(const InitArg& arg);
    ~PrevSomeASSelect() override;

    bool isFailed() const override;
    bool isFinished() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const int* mSeqBank_s{};
    // static_param at offset 0x40
    const int* mTargetBone_s{};
    // static_param at offset 0x48
    sead::SafeString mASName[6];
};
KSYS_CHECK_SIZE_NX150(PrevSomeASSelect, 0xa8);

}  // namespace uking::ai
