#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerDestinationTurn : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerDestinationTurn, PlayerAction)
public:
    explicit PlayerDestinationTurn(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

    /// Selects and starts the "DemoWait" / "DemoTurn" animation based on whether the player
    /// has already reached the destination yaw.
    virtual void updateAnimation();
    /// @return whether the turn animation has finished.
    virtual bool isAnimFinished() const;
    /// @return whether the action uses the part bind animation.
    virtual bool usesPartBind() const;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    float* mDestPosX_d{};
    // dynamic_param at offset 0x28
    float* mDestPosY_d{};
    // dynamic_param at offset 0x30
    float* mDestPosZ_d{};
    /// The yaw the player should turn to, computed from the destination position.
    s32 mDestinationYaw = 0;  // 0x38
};

}  // namespace uking::action
