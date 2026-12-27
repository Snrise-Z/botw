#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace uking::action {

class PlayerTalk : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerTalk, PlayerAction)
public:
    explicit PlayerTalk(const InitArg& arg);
    ~PlayerTalk() override;

    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /* 0x20 */ ksys::act::ModelBindInfo mModelBindInfo;
    // dynamic_param at offset 0xc0
    sead::SafeString mGreetingType_d{};
};
KSYS_CHECK_SIZE_NX150(PlayerTalk, 0xd0);

}  // namespace uking::action
