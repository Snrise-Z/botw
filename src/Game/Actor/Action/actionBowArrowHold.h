#pragma once

#include "Game/Actor/Action/actionBindAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BowArrowHold : public BindAction {
    SEAD_RTTI_OVERRIDE(BowArrowHold, BindAction)
public:
    explicit BowArrowHold(const InitArg& arg);

protected:
    void playBindAS() override {}
    ksys::act::Actor* getBindParentActor() override { return nullptr; }
};

}  // namespace uking::action
