#pragma once

#include "Game/Actor/Action/actionMessageSenderWolfLinkWarp.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class WolfLinkAmiiboWarp : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(WolfLinkAmiiboWarp, ksys::act::ai::Action)
public:
    explicit WolfLinkAmiiboWarp(const InitArg& arg);
    ~WolfLinkAmiiboWarp() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleAck_(const ksys::MessageAck& ack) override;

    // dynamic_param at offset 0x20
    sead::Vector3f* mTargetPos_d{};
    // 0x28: sends the warp message to the WolfLinkMgr
    MessageSenderWolfLinkWarp mMsgSender;
};
KSYS_CHECK_SIZE_NX150(WolfLinkAmiiboWarp, 0x48);

}  // namespace uking::action
