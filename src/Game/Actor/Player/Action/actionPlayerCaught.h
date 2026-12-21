#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "Game/Actor/actBoneOffsetActorBind.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerCaught : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerCaught, PlayerAction)
public:
    explicit PlayerCaught(const InitArg& arg);
    ~PlayerCaught() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    bool isChangeable() const override;

protected:
    void calc_() override;

    /// Binds the player's model to the bone of the actor that is carrying them.
    uking::act::BoneOffsetActorBind mBind;  // 0x20
};
KSYS_CHECK_SIZE_NX150(PlayerCaught, 0x98);

}  // namespace uking::action
