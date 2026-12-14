#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::action {

class PlayerWakeBoardReady : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerWakeBoardReady, PlayerAction)
public:
    explicit PlayerWakeBoardReady(const InitArg& arg);
    ~PlayerWakeBoardReady() override;

    bool isChangeable() const override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Finds a nearby sand seal or spawns a new one for the player to ride.
    bool acquireOrSpawnSandSeal();

    // dynamic_param at offset 0x20
    bool* mCreateSelf_d{};
    // dynamic_param at offset 0x28
    sead::SafeString mUniqueName_d{};

    /// Tracks the creation of the sand seal spawned by acquireOrSpawnSandSeal.
    ksys::act::BaseProcHandle mProcHandle;  // 0x38
};
KSYS_CHECK_SIZE_NX150(PlayerWakeBoardReady, 0x48);

}  // namespace uking::action
