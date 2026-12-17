#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class PlayerHangWallCatch : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerHangWallCatch, PlayerAction)
public:
    explicit PlayerHangWallCatch(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(PlayerHangWallCatch, 0x20);

}  // namespace uking::action
