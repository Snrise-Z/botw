#pragma once

#include "Game/Actor/Action/actionNPCWait.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NPCWaitOneTimeAction : public NPCWait {
    SEAD_RTTI_OVERRIDE(NPCWaitOneTimeAction, NPCWait)
public:
    explicit NPCWaitOneTimeAction(const InitArg& arg);
    ~NPCWaitOneTimeAction() override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(NPCWaitOneTimeAction, 0x40);

}  // namespace uking::action
