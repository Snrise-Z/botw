#pragma once

#include "Game/Actor/Action/actionActionEx.h"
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

private:
    /// Set once the current animation sequence reaches an AS hold event.
    bool mIsASHoldEvent = false;  // 0x1c
};

}  // namespace uking::action
