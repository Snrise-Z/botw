#pragma once

#include "Game/Actor/Action/actionForkTurn.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkAlwaysTurn : public ForkTurn {
    SEAD_RTTI_OVERRIDE(ForkAlwaysTurn, ForkTurn)
public:
    explicit ForkAlwaysTurn(const InitArg& arg);
    ~ForkAlwaysTurn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void getTargetPos(sead::Vector3f* out) override;

    // dynamic_param at offset 0xc0
    sead::Vector3f* mTargetPos_d{};
};
KSYS_CHECK_SIZE_NX150(ForkAlwaysTurn, 0xc8);

}  // namespace uking::action
