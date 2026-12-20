#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerHide : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerHide, PlayerAction)
public:
    explicit PlayerHide(const InitArg& arg);
    ~PlayerHide() override;

    bool init_(sead::Heap* heap) override;
    void loadParams_() override;

protected:
    bool oneShot_() override;

    // static_param at offset 0x20
    const bool* mHidden_s{};
};
KSYS_CHECK_SIZE_NX150(PlayerHide, 0x28);

}  // namespace uking::action
