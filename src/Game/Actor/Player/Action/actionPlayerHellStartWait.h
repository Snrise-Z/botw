#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerHellStartWait : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerHellStartWait, PlayerAction)
public:
    explicit PlayerHellStartWait(const InitArg& arg);
    ~PlayerHellStartWait() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    bool isChangeable() const override;

protected:
    void calc_() override;

    /// Counts how many frames the action has waited for the "hell" (trial) to start. Not read by
    /// any decompiled function yet.
    f32 mWaitTimer = 0.0f;  // 0x20
};
KSYS_CHECK_SIZE_NX150(PlayerHellStartWait, 0x28);

}  // namespace uking::action
