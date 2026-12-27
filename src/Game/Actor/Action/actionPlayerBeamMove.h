#pragma once

#include "Game/Actor/Action/actionWindCutter.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerBeamMove : public WindCutter {
    SEAD_RTTI_OVERRIDE(PlayerBeamMove, WindCutter)
public:
    explicit PlayerBeamMove(const InitArg& arg);
    ~PlayerBeamMove() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void updateMove() override;
    bool shouldDelete() override;
    f32 getRange() override;
    s32 getAttackPower() override;
};

}  // namespace uking::action
