#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PartHaveSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PartHaveSelect, ksys::act::ai::Ai)
public:
    explicit PartHaveSelect(const InitArg& arg);
    ~PartHaveSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    void calc_() override;
    void selectPartPresenceChild(ksys::act::ai::InlineParamPack* params);

    // static_param at offset 0x38
    const bool* mIsCheckEveryFrame_s{};
    // static_param at offset 0x40
    sead::SafeString mPartsKey_s{};
};
KSYS_CHECK_SIZE_NX150(PartHaveSelect, 0x50);

}  // namespace uking::ai
