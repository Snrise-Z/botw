#pragma once

#include "Game/Actor/AI/aiMessageSenderDemoCall.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AddDemoCall : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AddDemoCall, ksys::act::ai::Ai)
public:
    explicit AddDemoCall(const InitArg& arg);
    ~AddDemoCall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    // static_param at offset 0x38
    const bool* mOnlyOne_s{};
    // static_param at offset 0x40
    const bool* mIsBroadCastOnlyOne_s{};
    // static_param at offset 0x48
    sead::SafeString mEntryPoint_s{};
    // static_param at offset 0x58
    sead::SafeString mDemoName_s{};
    // 0x68
    MessageSenderDemoCall mSender;
    // 0x98
    bool mIsEventCalled{};
};
KSYS_CHECK_SIZE_NX150(AddDemoCall, 0xa0);

}  // namespace uking::ai
