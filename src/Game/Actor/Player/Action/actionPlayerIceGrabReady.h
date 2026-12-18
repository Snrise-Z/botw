#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::action {

class PlayerIceGrabReady : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerIceGrabReady, PlayerAction)
public:
    explicit PlayerIceGrabReady(const InitArg& arg);
    ~PlayerIceGrabReady() override;

    bool isChangeable() const override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

protected:
    void calc_() override;

    /// Tracks the creation of the ice block actor spawned by enter_.
    ksys::act::BaseProcHandle mProcHandle;  // 0x20
};
KSYS_CHECK_SIZE_NX150(PlayerIceGrabReady, 0x30);

}  // namespace uking::action
