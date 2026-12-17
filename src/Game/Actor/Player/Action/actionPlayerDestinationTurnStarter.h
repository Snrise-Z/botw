#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class PlayerDestinationTurnStarter : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerDestinationTurnStarter, PlayerAction)
public:
    explicit PlayerDestinationTurnStarter(const InitArg& arg);
    ~PlayerDestinationTurnStarter() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Starts playing the "DemoWait" animation if it is not already playing.
    virtual void updateAnimation();
    /// @return whether the turn animation has finished.
    virtual bool isAnimFinished() const;
    /// @return whether the action uses the part bind animation.
    virtual bool usesPartBind() const;

protected:
    void calc_() override;

    /// The yaw the player should turn to, computed from the starter actor's position.
    s32 mDestinationYaw = 0;  // 0x20
    /// Link to the actor that the starter action turns towards.
    ksys::act::BaseProcLink mProcLink;  // 0x28
};

}  // namespace uking::action
