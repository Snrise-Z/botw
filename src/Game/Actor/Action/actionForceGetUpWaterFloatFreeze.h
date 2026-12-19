#pragma once

#include "Game/Actor/Action/actionWaterFloatFreeze.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForceGetUpWaterFloatFreeze : public WaterFloatFreeze {
    SEAD_RTTI_OVERRIDE(ForceGetUpWaterFloatFreeze, WaterFloatFreeze)
public:
    explicit ForceGetUpWaterFloatFreeze(const InitArg& arg);
    ~ForceGetUpWaterFloatFreeze() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x78
    sead::SafeString mASName_s{};
    // 0x88: 0 on enter; 1 on the first calc; 2 once the velocities have been cleared, after
    // which the base class's calc_ is run.
    s32 mState{};
};

KSYS_CHECK_SIZE_NX150(ForceGetUpWaterFloatFreeze, 0x90);

}  // namespace uking::action
