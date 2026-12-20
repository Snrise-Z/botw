#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerGuardJustFall : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerGuardJustFall, PlayerAction)
public:
    explicit PlayerGuardJustFall(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    bool isChangeable() const override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(PlayerGuardJustFall, 0x20);

}  // namespace uking::action
