#pragma once

#include "Game/Actor/Action/actionAscendingCurrent.h"
#include "Game/Actor/actActorTimer.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class RisingAirOneTime : public AscendingCurrent {
    SEAD_RTTI_OVERRIDE(RisingAirOneTime, AscendingCurrent)
public:
    explicit RisingAirOneTime(const InitArg& arg);
    ~RisingAirOneTime() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    /// Forwards to the wind volume helper; the helper's class is not modelled yet.
    void activateCurrent() override;

    // static_param at offset 0x80
    const float* mLostCounter_s{};
    /* 0x88 */ uking::ActorTimer mTimer;
};
KSYS_CHECK_SIZE_NX150(RisingAirOneTime, 0xa0);

}  // namespace uking::action
