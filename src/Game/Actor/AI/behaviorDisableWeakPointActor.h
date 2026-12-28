#pragma once

#include "Game/Actor/System/actMessageSenderDisableWeakPoint.h"
#include "Game/Actor/System/actMessageSenderEnableWeakPoint.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class DisableWeakPointActor : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(DisableWeakPointActor, ksys::act::ai::Behavior)
public:
    explicit DisableWeakPointActor(const InitArg& arg);
    ~DisableWeakPointActor() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    void sendToWeakPoint(act::MessageSender& sender);

    /* 0x28 */ sead::SafeString mWeakPointKey;
    /* 0x38 */ act::MessageSenderDisableWeakPoint mDisable;
    /* 0x50 */ act::MessageSenderEnableWeakPoint mEnable;
};
KSYS_CHECK_SIZE_NX150(DisableWeakPointActor, 0x68);

}  // namespace uking::behavior
