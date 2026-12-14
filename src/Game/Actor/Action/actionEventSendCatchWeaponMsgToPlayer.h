#pragma once

#include "Game/Actor/System/actMessageSenderCatchWeapon.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EventSendCatchWeaponMsgToPlayer : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EventSendCatchWeaponMsgToPlayer, ksys::act::ai::Action)
public:
    explicit EventSendCatchWeaponMsgToPlayer(const InitArg& arg);
    ~EventSendCatchWeaponMsgToPlayer() override;

    bool init_(sead::Heap* heap) override;
    void loadParams_() override;

protected:
    bool oneShot_() override;

    // 0x20
    uking::act::MessageSenderCatchWeapon mMsgSender;
};
KSYS_CHECK_SIZE_NX150(EventSendCatchWeaponMsgToPlayer, 0x50);

}  // namespace uking::action
