#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class PlayerEventStartWait : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerEventStartWait, PlayerAction)
public:
    explicit PlayerEventStartWait(const InitArg& arg);
    ~PlayerEventStartWait() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    bool isChangeable() const override;

protected:
    void calc_() override;

private:
    /// Counts how many frames the action has waited for the event to actually start.
    f32 mWaitTimer = 0.0f;  // 0x20
};
KSYS_CHECK_SIZE_NX150(PlayerEventStartWait, 0x28);

}  // namespace uking::action
