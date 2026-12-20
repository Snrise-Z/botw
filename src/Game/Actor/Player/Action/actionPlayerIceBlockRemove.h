#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::action {

class PlayerIceBlockRemove : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerIceBlockRemove, PlayerAction)
public:
    explicit PlayerIceBlockRemove(const InitArg& arg);
    ~PlayerIceBlockRemove() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    bool isChangeable() const override;

protected:
    void calc_() override;

    /// Held while the ice block actors are removed. Not read by any decompiled function yet.
    ksys::act::BaseProcHandle mIceBlockHandle;  // 0x20
};
KSYS_CHECK_SIZE_NX150(PlayerIceBlockRemove, 0x30);

}  // namespace uking::action
