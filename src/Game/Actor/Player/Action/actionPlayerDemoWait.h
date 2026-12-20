#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class PlayerDemoWait : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerDemoWait, PlayerAction)
public:
    explicit PlayerDemoWait(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(PlayerDemoWait, 0x20);

}  // namespace uking::action
