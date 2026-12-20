#pragma once

#include "Game/Actor/AI/aiMessageSenderDemoCall.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AddBasicLinkOn : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AddBasicLinkOn, ksys::act::ai::Ai)
public:
    explicit AddBasicLinkOn(const InitArg& arg);
    ~AddBasicLinkOn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    // static_param at offset 0x38
    const bool* mOnlyOne_s{};
    // static_param at offset 0x40
    const bool* mIsBroadCastOnlyOne_s{};
    // 0x48
    MessageSenderDemoCall mSender;
};
KSYS_CHECK_SIZE_NX150(AddBasicLinkOn, 0x78);

}  // namespace uking::ai
