#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class PlayerDemoAirWait : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerDemoAirWait, PlayerAction)
public:
    explicit PlayerDemoAirWait(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(PlayerDemoAirWait, 0x20);

}  // namespace uking::action
