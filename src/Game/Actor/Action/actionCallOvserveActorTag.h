#pragma once

#include "Game/Actor/Action/actionMessageSenderTargetNotice.h"
#include "Game/Actor/Area/Action/actionAreaObserveActorAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CallOvserveActorTag : public AreaObserveActorAction {
    SEAD_RTTI_OVERRIDE(CallOvserveActorTag, AreaObserveActorAction)
public:
    explicit CallOvserveActorTag(const InitArg& arg);
    ~CallOvserveActorTag() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor) override;

protected:
    void calc_() override;

    // 0x98
    MessageSenderTargetNotice mMessageSender;
};
KSYS_CHECK_SIZE_NX150(CallOvserveActorTag, 0xc8);

}  // namespace uking::action
