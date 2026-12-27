#pragma once

#include "Game/Actor/Action/actionForkKeepRotateTurn.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"

namespace uking::action {

class ForkHoverKeepRotateTurn : public ForkKeepRotateTurn {
    SEAD_RTTI_OVERRIDE(ForkHoverKeepRotateTurn, ForkKeepRotateTurn)
public:
    explicit ForkHoverKeepRotateTurn(const InitArg& arg);
    ~ForkHoverKeepRotateTurn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /* 0x68 */ ksys::act::CCAccessor mCCAccessor;
};
KSYS_CHECK_SIZE_NX150(ForkHoverKeepRotateTurn, 0x70);

}  // namespace uking::action
