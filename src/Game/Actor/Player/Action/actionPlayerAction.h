#pragma once

#include "Game/Actor/Action/actionActionEx.h"
#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerAction : public ActionEx {
    SEAD_RTTI_OVERRIDE(PlayerAction, ActionEx)
public:
    explicit PlayerAction(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

protected:
    void calc_() override;

    act::Player* getPlayer() const { return static_cast<act::Player*>(getActor()); }

    /// Checks whether the current animation sequence has finished or reached an AS hold event,
    /// handling the state transition in the latter case.
    virtual bool checkASFinishedOrHoldEvent();

    /// Set once the current animation sequence reaches an AS hold event.
    bool mIsASHoldEvent = false;  // 0x1c
};

}  // namespace uking::action
