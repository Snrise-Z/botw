#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PartsNoticeSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PartsNoticeSelect, ksys::act::ai::Ai)
public:
    explicit PartsNoticeSelect(const InitArg& arg);
    ~PartsNoticeSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    bool isFailed() const override;
    bool isFinished() const override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns whether the parts actor named by `mPartsName_s` is being calculated and has the
    /// "noticed" flag (flag 2 bit 25) set.
    bool isPartsActorCalcAndFlagged();

    // static_param at offset 0x38
    sead::SafeString mPartsName_s{};
};
KSYS_CHECK_SIZE_NX150(PartsNoticeSelect, 0x48);

}  // namespace uking::ai
