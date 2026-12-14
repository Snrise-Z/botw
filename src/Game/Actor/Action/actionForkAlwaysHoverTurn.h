#pragma once

#include "Game/Actor/Action/actionForkAlwaysTurn.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"

namespace uking::action {

class ForkAlwaysHoverTurn : public ForkAlwaysTurn {
    SEAD_RTTI_OVERRIDE(ForkAlwaysHoverTurn, ForkAlwaysTurn)
public:
    explicit ForkAlwaysHoverTurn(const InitArg& arg);
    ~ForkAlwaysHoverTurn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void applyPosReduceRatio(f32 ratio) override;

    // 0xc8
    ksys::act::CCAccessor mCCAccessor;
};
KSYS_CHECK_SIZE_NX150(ForkAlwaysHoverTurn, 0xd0);

}  // namespace uking::action
