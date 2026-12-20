#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerHorseGetOffInDemo : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerHorseGetOffInDemo, PlayerAction)
public:
    explicit PlayerHorseGetOffInDemo(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    bool isChangeable() const override;

protected:
    void calc_() override;

    /// Counts how many frames the action has been running. Not read by any decompiled function
    /// yet.
    s32 mFrameCounter = 0;  // 0x20
};
KSYS_CHECK_SIZE_NX150(PlayerHorseGetOffInDemo, 0x28);

}  // namespace uking::action
