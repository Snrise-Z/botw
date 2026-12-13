#pragma once

#include "Game/Actor/Action/actionOnetimeStopASPlay.h"
#include "Game/Actor/actMessageSenderEnemyNotice.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SendNoticeMessageBase : public OnetimeStopASPlay {
    SEAD_RTTI_OVERRIDE(SendNoticeMessageBase, OnetimeStopASPlay)
public:
    explicit SendNoticeMessageBase(const InitArg& arg);
    ~SendNoticeMessageBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void setNoticeTarget();

    // static_param at offset 0x48
    sead::SafeString mTargetActorName_s{};
    // 0x58
    uking::act::MessageSenderEnemyNotice mSender;
};
KSYS_CHECK_SIZE_NX150(SendNoticeMessageBase, 0xb0);

}  // namespace uking::action
